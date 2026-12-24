/* func_0018B6F0 -- 3844 bytes.
 *
 * A function of the boot executable at 0x0018B6F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * The integer-only formatter of the C library, _vfiprintf_r. Formats integers,
 * characters and strings by a format text and an argument list and sends each
 * piece to a stream at once. A string stream receives the bytes in its own
 * buffer, never beyond the space left; any other stream passes them to a small
 * output buffer that is flushed at the end. Returns the number of characters
 * produced. The equal cases for the two 64-bit lengths, and the default case for
 * an unknown number base, which is never reached, are present in the retail
 * code.
 *
 * Follows newlib/libc/stdio/vfprintf.c; newlib's notice is kept at the end of
 * the file. This is not an unchanged vendor file.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_vfiprintf_r.c.
 */

struct _reent;

typedef struct {
    unsigned char *_p;      /* 0x00 */
    int _r;                 /* 0x04 */
    int _w;                 /* 0x08 */
    short _flags;           /* 0x0C */
    short _file;            /* 0x0E */
} FILE;

typedef void *va_list;

extern struct _reent *D_001CF8E4;
extern int D_001D00E0;
extern int func_00187870(struct _reent *data, int *wide, const char *text, unsigned int size, int *state);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern void *memchr(const void *text, int value, unsigned int size);
extern unsigned int strlen(const char *text);
extern char *func_0018B408(char *buffer, char *digits, char *end, int *size);
extern int func_0018B5B8(int fd, const unsigned char *source, unsigned int size, int flush);

#define STRING_STREAM 0x200 /* stream flag: the destination is a string */

#define ALT 0x001
#define HEXPREFIX 0x002
#define LADJUST 0x004
#define LONGINT 0x010
#define QUADINT 0x020
#define SHORTINT 0x040
#define ZEROPAD 0x080
#define SEPARATORS 0x200

#define BUF 40
#define PADSIZE 16

static const char blanks[PADSIZE] = "                ";
static const char zeroes[PADSIZE] = "0000000000000000";

/* Every argument takes one eight-byte slot. */
#define ARG(type) (*(type *)((ap += 8) - 8))

#define SARG() \
    (flags & QUADINT ? ARG(long) \
     : flags & LONGINT ? ARG(long) \
     : flags & SHORTINT ? (long)(short)ARG(int) : (long)ARG(int))

#define UARG() \
    (flags & QUADINT ? ARG(unsigned long) \
     : flags & LONGINT ? ARG(unsigned long) \
     : flags & SHORTINT ? (unsigned long)(unsigned short)ARG(int) : (unsigned long)ARG(unsigned int))

#define PRINT(ptr, len) \
{ \
    if (fp->_flags & STRING_STREAM) { \
        if (fp->_w > (len)) { \
            memcpy(fp->_p, (ptr), (len)); \
            fp->_p += (len); \
            fp->_w -= (len); \
        } else { \
            memcpy(fp->_p, (ptr), fp->_w); \
            fp->_p += fp->_w; \
            fp->_w = 0; \
        } \
    } else { \
        if (fp->_flags == 0 && fp->_file == 0) \
            fp->_file = 1; \
        func_0018B5B8(fp->_file, (const unsigned char *)(ptr), (len), 0); \
    } \
}

#define PAD(howmany, with) \
{ \
    if ((n = (howmany)) > 0) { \
        while (n > PADSIZE) { \
            PRINT(with, PADSIZE); \
            n -= PADSIZE; \
        } \
        PRINT(with, n); \
    } \
}

#define is_digit(c) ((unsigned int)((c) - '0') <= 9)
#define to_digit(c) ((c) - '0')
#define to_char(n) ((n) + '0')

int func_0018B6F0(void *data, FILE *fp, const char *fmt0, va_list ap)
{
    char *fmt;
    int ch;
    int n;
    int m;
    char *cp;
    int flags;
    int ret;
    int width;
    int prec;
    char sign;
    int wc;
    unsigned long value;
    enum { OCT, DEC, HEX } base;
    int dprec;
    int realsz;
    int size;
    char *xdigs;
    char buf[BUF];
    char ox[2];
    int state = 0;

    fmt = (char *)fmt0;
    ret = 0;

    for (;;) {
        cp = fmt;
        while ((n = func_00187870(D_001CF8E4, &wc, fmt, D_001D00E0, &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            PRINT(cp, m);
            ret += m;
        }
        if (n <= 0)
            goto done;
        if (fp->_w <= 0 && (fp->_flags & STRING_STREAM))
            return ret;
        fmt++;

        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

rflag:
        ch = *fmt++;
reswitch:
        switch (ch) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto rflag;
        case '#':
            flags |= ALT;
            goto rflag;
        case '\'':
            flags |= SEPARATORS;
            goto rflag;
        case '*':
            if ((width = ARG(int)) >= 0)
                goto rflag;
            width = -width;
            /* fall through */
        case '-':
            flags |= LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = ARG(int);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while (is_digit(ch)) {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':
            flags |= ZEROPAD;
            goto rflag;
        case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            } while (is_digit(ch));
            width = n;
            goto reswitch;
        case 'h':
            flags |= SHORTINT;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= QUADINT;
            } else {
                flags |= LONGINT;
            }
            goto rflag;
        case 'q':
            flags |= QUADINT;
            goto rflag;
        case 'c':
            *(cp = buf) = ARG(int);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= LONGINT;
            /* fall through */
        case 'd':
        case 'i':
            value = SARG();
            if ((long)value < 0) {
                value = -value;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'n':
            if (flags & QUADINT)
                *ARG(long *) = ret;
            else if (flags & LONGINT)
                *ARG(long *) = ret;
            else if (flags & SHORTINT)
                *ARG(short *) = ret;
            else
                *ARG(int *) = ret;
            continue;
        case 'O':
            flags |= LONGINT;
            /* fall through */
        case 'o':
            value = UARG();
            base = OCT;
            goto nosign;
        case 'p':
            value = (unsigned long)(int)ARG(void *);
            base = HEX;
            xdigs = "0123456789abcdef";
            flags |= HEXPREFIX;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = ARG(char *)) == 0)
                cp = "(null)";
            if (prec >= 0) {
                char *p = memchr(cp, 0, prec);

                if (p != 0) {
                    size = p - cp;
                    if (size > prec)
                        size = prec;
                } else {
                    size = prec;
                }
            } else {
                size = strlen(cp);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= LONGINT;
            /* fall through */
        case 'u':
            value = UARG();
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = "0123456789ABCDEF";
            goto hex;
        case 'x':
            xdigs = "0123456789abcdef";
hex:
            value = UARG();
            base = HEX;
            if ((flags & ALT) && value != 0)
                flags |= HEXPREFIX;
nosign:
            sign = '\0';
number:
            if ((dprec = prec) >= 0)
                flags &= ~ZEROPAD;
            cp = buf + BUF;
            if (value != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = to_char(value & 7);
                        value >>= 3;
                    } while (value);
                    if ((flags & ALT) && *cp != '0')
                        *--cp = '0';
                    break;
                case DEC:
                    while (value >= 10) {
                        *--cp = to_char(value % 10);
                        value /= 10;
                    }
                    *--cp = to_char(value);
                    break;
                case HEX:
                    do {
                        *--cp = xdigs[value & 15];
                        value >>= 4;
                    } while (value);
                    break;
                default:
                    cp = "bug in vfprintf: bad base";
                    size = strlen(cp);
                    goto skipsize;
                }
            }
            if (base == DEC && (flags & SEPARATORS))
                cp = func_0018B408(buf, cp, buf + BUF, &size);
            else
                size = buf + BUF - cp;
skipsize:
            break;
        default:
            if (ch == '\0')
                goto done;
            cp = buf;
            *cp = ch;
            size = 1;
            sign = '\0';
            break;
        }

        realsz = dprec > size ? dprec : size;
        if (sign)
            realsz++;
        else if (flags & HEXPREFIX)
            realsz += 2;

        if ((flags & (LADJUST | ZEROPAD)) == 0)
            PAD(width - realsz, blanks);
        if (sign) {
            PRINT(&sign, 1);
        } else if (flags & HEXPREFIX) {
            ox[0] = '0';
            ox[1] = ch;
            PRINT(ox, 2);
        }
        if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD)
            PAD(width - realsz, zeroes);
        PAD(dprec - size, zeroes);
        PRINT(cp, size);
        if (flags & LADJUST)
            PAD(width - realsz, blanks);
        ret += width > realsz ? width : realsz;
    }

done:
    if (!(fp->_flags & STRING_STREAM))
        func_0018B5B8(fp->_file, 0, 0, 1);
    return ret;
}

/* Upstream permission notice of newlib: */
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
