/* func_00192910 -- 3348 bytes.
 *
 * A function of the boot executable at 0x00192910; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Formats text and gives every character to an output function. Knows the
 * flags minus, plus, zero, space and number sign, width, precision, the sizes
 * l and h, and the conversions o, x, X, d, i, u, e, f, s, c and p. Any other
 * letter is printed itself. Ends with a zero character and returns the number
 * of characters that the output function reported. A null string is printed as
 * (null) without counting it. As in the retail code, a plain character is
 * tested for zero again before it is printed, and a signed value that is not
 * zero is tested again before its first digit.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED25A8.c.
 */

typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_00192738(FormatOutput output, void *context, unsigned int *remaining, double value);

#define LEFT 0x001          /* - */
#define PLUS 0x002          /* + */
#define ZEROS 0x004         /* 0 */
#define SPACE 0x008         /* blank */
#define PREFIX 0x010        /* # */
#define PRECISION 0x020     /* . */
#define LONG 0x040          /* l */
#define SHORT 0x080         /* h */
#define CHARACTER 0x100

#define BUFFER 32

/* Every argument takes one eight-byte slot. */
#define ARG(type) (*(type *)((args += 8) - 8))

#define PUT(ch) (total += output(context, &remaining, (ch)))

#define is_digit(c) ((c) >= '0' && (c) <= '9')

int func_00192910(FormatOutput output, void *context, unsigned int remaining, const char *format, char *args)
{
    char buffer[BUFFER];
    char prefix[32];
    char *end = &buffer[BUFFER - 1];
    int flags;
    int width;
    int precision;
    int prefix_size;
    int length;
    int total = 0;
    int i;
    char pad;
    char *p;
    char *text;
    char *string;
    const char *digits;
    long value;
    float number;

    while (*format != 0) {
        flags = 0;
        width = 0;
        precision = 0;
        prefix_size = 0;
        if (*format != '%')
            goto plain;
flag:
        format++;
        switch (*format) {
        case '-':
            flags |= LEFT;
            goto flag;
        case '+':
            flags |= PLUS;
            goto flag;
        case '0':
            flags |= ZEROS;
            goto flag;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            i = 0;
            do {
                i = i * 10 + (*format - '0');
                format++;
            } while (is_digit(*format));
            width = i;
digits_done:
            if (*format == 0)
                goto next;
            format--;
            goto flag;
        case '.':
            format++;
            flags |= PRECISION;
            if (*format == '*') {
                i = ARG(int);
                precision = i > -1 ? i : -1;
                goto flag;
            }
            i = 0;
            while (is_digit(*format)) {
                i = i * 10 + (*format - '0');
                format++;
            }
            precision = i > -1 ? i : -1;
            goto digits_done;
        case ' ':
            flags |= SPACE;
            goto flag;
        case '#':
            flags |= PREFIX;
            goto flag;
        case 'l':
            flags |= LONG;
            goto flag;
        case 'h':
            flags |= SHORT;
            goto flag;
        case 'o':
            if (flags & LONG)
                value = ARG(unsigned long);
            else if (flags & SHORT)
                value = ARG(unsigned short);
            else
                value = ARG(unsigned int);
            p = end;
            if (value == 0) {
                if (!(flags & PRECISION) || precision != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = (value & 7) + '0';
                    value = (unsigned long)value >> 3;
                } while (value != 0);
                if (flags & PREFIX)
                    *p-- = '0';
            }
            text = p + 1;
            length = end - p;
            break;
        case 'x':
            digits = "0123456789abcdef";
            if (flags & PREFIX) {
                prefix[0] = '0';
                prefix[1] = 'x';
                prefix_size = 2;
            }
            goto hexadecimal;
        case 'X':
            digits = "0123456789ABCDEF";
            if (flags & PREFIX) {
                prefix[0] = '0';
                prefix[1] = 'X';
                prefix_size = 2;
            }
hexadecimal:
            if (flags & LONG)
                value = ARG(unsigned long);
            else if (flags & SHORT)
                value = ARG(unsigned short);
            else
                value = ARG(unsigned int);
            p = end;
            if (value == 0) {
                prefix_size = 0;
                if (!(flags & PRECISION) || precision != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = digits[value & 15];
                    value = (unsigned long)value >> 4;
                } while (value != 0);
            }
            text = p + 1;
            length = end - p;
            break;
        case 'd':
        case 'i':
            if (flags & LONG)
                value = ARG(long);
            else if (flags & SHORT)
                value = ARG(short);
            else
                value = ARG(int);
            p = end;
            if (value >= 0) {
                if (flags & PLUS) {
                    prefix[0] = '+';
                    prefix_size = 1;
                } else if (flags & SPACE) {
                    prefix[0] = ' ';
                    prefix_size = 1;
                }
            } else {
                prefix[0] = '-';
                prefix_size = 1;
            }
            if (value == 0) {
                if (!(flags & PRECISION) || precision != 0)
                    *p-- = '0';
            } else {
                if (value < 0)
                    value = -value;
                while (value != 0) {
                    *p-- = value % 10 + '0';
                    value /= 10;
                }
            }
            text = p + 1;
            length = end - p;
            break;
        case 'u':
            if (flags & LONG)
                value = ARG(unsigned long);
            else if (flags & SHORT)
                value = ARG(unsigned short);
            else
                value = ARG(unsigned int);
            p = end;
            if (value == 0) {
                if (!(flags & PRECISION) || precision != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = (unsigned long)value % 10 + '0';
                    value = (unsigned long)value / 10;
                } while (value != 0);
            }
            text = p + 1;
            length = end - p;
            break;
        case 'e':
        case 'f':
            number = ARG(double);
            if (number == 0.0f)
                PUT('0');
            else
                total += func_00192738(output, context, &remaining, number);
            goto next;
        case 's':
            string = ARG(char *);
            if (string == 0) {
                output(context, &remaining, '(');
                output(context, &remaining, 'n');
                output(context, &remaining, 'u');
                output(context, &remaining, 'l');
                output(context, &remaining, 'l');
                output(context, &remaining, ')');
                goto next;
            }
            p = string;
            if (flags & PRECISION) {
                for (i = 0; i < precision && *p++ != 0; i++)
                    ;
                length = i;
            } else {
                length = 0;
                while (*p != 0) {
                    p++;
                    length++;
                }
            }
            text = string;
            break;
        case 'c':
            value = ARG(char);
            flags |= CHARACTER;
            precision = 1;
            p = end;
            *p-- = value;
            text = p + 1;
            length = end - p;
            break;
        case 'p':
            value = ARG(unsigned int);
            digits = "0123456789abcdef";
            p = end;
            if (value == 0) {
                if (!(flags & PRECISION) || precision != 0)
                    *p-- = '0';
            } else {
                do {
                    *p-- = digits[value & 15];
                    value = (unsigned long)value >> 4;
                } while (value != 0);
            }
            prefix[0] = '0';
            prefix[1] = 'x';
            prefix_size = 2;
            text = p + 1;
            length = end - p;
            break;
        default:
            if (*format == 0)
                goto next;
            flags |= CHARACTER;
            precision = 1;
            p = end;
            *p-- = *format;
            text = p + 1;
            length = end - p;
            break;
        }

        if (length < precision)
            precision -= length;
        else
            precision = 0;
        p = text + length;
        width = width - length - prefix_size - precision;
        if (flags & CHARACTER) {
            pad = ' ';
            if ((flags & ZEROS) && width > 0)
                pad = '0';
        } else {
            pad = ' ';
            if ((flags & (ZEROS | PRECISION)) == ZEROS && width > 0)
                pad = '0';
        }
        if (flags & LEFT) {
            for (i = 0; i < prefix_size; i++)
                PUT(prefix[i]);
            for (i = 0; i < precision; i++)
                PUT('0');
            while (text < p)
                PUT(*text++);
            for (i = 0; i < width; i++)
                PUT(' ');
        } else if (flags & ZEROS) {
            if (pad == '0') {
                for (i = 0; i < prefix_size; i++)
                    PUT(prefix[i]);
                for (i = 0; i < width; i++)
                    PUT(pad);
            } else {
                for (i = 0; i < width; i++)
                    PUT(pad);
                for (i = 0; i < prefix_size; i++)
                    PUT(prefix[i]);
            }
            for (i = 0; i < precision; i++)
                PUT('0');
            while (text < p)
                PUT(*text++);
        } else {
            for (i = 0; i < width; i++)
                PUT(pad);
            for (i = 0; i < prefix_size; i++)
                PUT(prefix[i]);
            for (i = 0; i < precision; i++)
                PUT('0');
            while (text < p)
                PUT(*text++);
        }
        goto next;
plain:
        if (*format != 0)
            PUT(*format);
next:
        if (*format != 0)
            format++;
    }
    output(context, &remaining, 0);
    return total;
}
