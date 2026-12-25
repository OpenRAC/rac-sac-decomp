/* func_001874C8 -- 240 bytes.
 *
 * A function of the boot executable at 0x001874C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the character class of a scanf format, such as [a-z] or [^,], and
 * fills a 256-byte table with 1 for every accepted character and 0 for the
 * others, or the reverse after a caret. Returns the format position after the
 * closing bracket, or the position of the terminator when the class is not
 * closed.
 *
 * Follows __sccl in newlib/libc/stdio/vfscanf.c of newlib, whose notice is
 * kept below. This is not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__sccl.c.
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

char *func_001874C8(char *table, char *format)
{
    int first;
    int c;                  /* table index, then the character that was just read */
    int accepted;

    first = *format++;
    if (first == '^') {
        accepted = 1;
        first = *format++;
    } else {
        accepted = 0;
    }
    for (c = 0; c < 256; c++)
        table[c] = accepted;
    if (first == 0)
        return format - 1;

    accepted = 1 - accepted;
    for (;;) {
        table[first] = accepted;
read_next:
        c = *format++;
        switch (c) {
        case 0:
            return format - 1;
        case '-':
            c = *format;
            if (c == ']' || c < first) {
                first = '-';
                break;
            }
            format++;
            do {
                table[++first] = accepted;
            } while (first < c);
            goto read_next;
        case ']':
            return format;
        default:
            first = c;
            break;
        }
    }
}
