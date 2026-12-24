/* Sprintf__9ApeStringPcPCce -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats a string into the given buffer and returns what the library formatter
 * returns.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/fiprintf.c.
 */

typedef char *va_list;

#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x30))

extern int vsprintf(char *out, const char *format, va_list args);

int Sprintf__9ApeStringPcPCce(char *out, const char *format, ...)
{
    va_list args;

    va_start(args, format);
    return vsprintf(out, format, args);
}
