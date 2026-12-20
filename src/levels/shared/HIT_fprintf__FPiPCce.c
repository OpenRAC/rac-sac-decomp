/* HIT_fprintf__FPiPCce -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formatted print to a stream handle: when the handle is non-null the
 * format is passed on to vfprintf with the variable arguments, otherwise
 * nothing is printed and zero is returned.
 */

typedef void *va_list;
#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x30))

extern int vfprintf(int *fp, const char *fmt, va_list ap);

int HIT_fprintf__FPiPCce(int *fp, const char *format, ...)
{
    va_list args;
    int result;

    result = 0;
    va_start(args, format);
    if (fp != 0) {
        result = vfprintf(fp, format, args);
    }
    return result;
}
