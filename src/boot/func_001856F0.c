/* func_001856F0 -- 88 bytes.
 *
 * A function of the boot executable at 0x001856F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Initializes a standard stream: sets its owner, flags, file number and the
 * read, write, seek and close functions, and clears its position, counts and
 * buffer. The stream itself is the cookie of the four functions. It follows std
 * of newlib libc/stdio/findfp.c, whose notice is below.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/std_01ECF398.c.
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
typedef int (*FileRead)(void *, char *, int);
typedef int (*FileWrite)(void *, const char *, int);
typedef long (*FileSeek)(void *, long, int);
typedef int (*FileClose)(void *);

typedef struct Stream {
    unsigned char *cursor;
    int read_count;
    int write_count;
    short flags;
    short number;
    unsigned char *buffer;
    int buffer_size;
    int line_buffer_size;
    void *cookie;
    FileRead read;
    FileWrite write;
    FileSeek seek;
    FileClose close;
    unsigned char extra[0x54 - 0x30];
    struct _reent *owner;
} Stream;

extern int func_00186848(void *cookie, char *dest, int size);
extern int func_001868B0(void *cookie, const char *src, int size);
extern long func_00186930(void *cookie, long offset, int mode);
extern int func_00186998(void *cookie);

void func_001856F0(Stream *stream, int flags, int file, struct _reent *owner) {
    stream->owner = owner;
    stream->flags = flags;
    stream->number = file;
    stream->read = func_00186848;
    stream->write = func_001868B0;
    stream->seek = func_00186930;
    stream->close = func_00186998;
    stream->read_count = 0;
    stream->write_count = 0;
    stream->buffer = 0;
    stream->line_buffer_size = 0;
    stream->cookie = stream;
    stream->cursor = 0;
}
