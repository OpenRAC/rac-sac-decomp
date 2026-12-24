/* Snprintf__9ApeStringPciPCce -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats into a buffer of limited size.
 */

typedef char *va_list;

#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x28))

extern int vsnprintf(char *out, unsigned int size, const char *format, va_list args);

int Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...)
{
    va_list args;

    va_start(args, format);
    return vsnprintf(out, size, format, args);
}
