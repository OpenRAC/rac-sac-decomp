/* func_0018A2F0 -- 204 bytes.
 *
 * A function of the boot executable at 0x0018A2F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Formatted output to a stream. Scans the format for a conversion that needs
 * floating point (E, G, L, e, f, g): with one, the call goes to the full
 * formatter func_0018A3C0, otherwise to the integer-only func_0018B6F0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/vfprintf.c.
 */

struct _reent;
typedef struct _FILE {
    unsigned char _pad0[0x54];
    struct _reent *_data;
} FILE;

extern int func_0018A3C0(struct _reent *, FILE *, const char *, void *);
extern int func_0018B6F0(struct _reent *, FILE *, const char *, void *);

int func_0018A2F0(FILE *fp, const char *fmt, void *ap) {
    const char *p = fmt;
    signed char c;

    while (*p != 0) {
        if (*p == '%' && p[1] != 0) {
            p++;
            while (*p < 'A' && p[1] != 0)
                p++;
            c = *(unsigned char *)p - 'E';
            switch (c) {
            case 'E' - 'E':
            case 'G' - 'E':
            case 'L' - 'E':
            case 'e' - 'E':
            case 'f' - 'E':
            case 'g' - 'E':
                return func_0018A3C0(fp->_data, fp, fmt, ap);
            }
        }
        p++;
    }
    return func_0018B6F0(fp->_data, fp, fmt, ap);
}
