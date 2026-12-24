/* func_00186250 -- 196 bytes.
 *
 * A function of the boot executable at 0x00186250; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a stream its one-byte buffer and marks it unbuffered. A regular file
 * with the standard seek function also gets the block size 1024 and the flag
 * for optimised seeking, any other stream the flag against it.
 *
 * Follows newlib/libc/stdio/makebuf.c of newlib, whose notice is kept below. This is
 * not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__smakebuf.c.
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
typedef long (*StreamSeek)(void *, long, int);

typedef struct {
    unsigned char *cursor;
    int read_count;
    int write_count;
    unsigned short flags;
    short descriptor;
    unsigned char *buffer;
    int buffer_size;
    unsigned char pad18[0x10];
    StreamSeek seek;
    unsigned char pad2c[0x17];
    unsigned char small_buffer[1];
    unsigned char pad44[8];
    unsigned int block_size;
    unsigned char pad50[4];
    struct _reent *owner;
} Stream;

typedef struct {
    unsigned int device;
    unsigned int mode;
    unsigned char remainder[0x68];
} FileStatus;

extern int func_0018EF48(struct _reent *owner, int descriptor, void *status);
extern long func_00186930(void *cookie, long offset, int whence);

void func_00186250(Stream *stream) {
    FileStatus status;
    if (stream->flags & 2) {
        stream->cursor = stream->small_buffer;
        stream->buffer = stream->small_buffer;
        stream->buffer_size = 1;
        return;
    }
    if (stream->descriptor >= 0 && func_0018EF48(stream->owner, stream->descriptor, &status) >= 0 &&
        (status.mode & 0xF000) == 0x8000 && stream->seek == func_00186930) {
        stream->block_size = 0x400;
        stream->flags |= 0x400;
    } else {
        stream->flags |= 0x800;
    }
    stream->cursor = stream->small_buffer;
    stream->buffer_size = 1;
    stream->flags |= 2;
    stream->buffer = stream->small_buffer;
}
