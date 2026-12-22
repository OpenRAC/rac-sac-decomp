/* Make__9ApeStringPCce -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats a string into the next of eight rotating 1 KB buffers and returns
 * that buffer.
 */

typedef char *va_list;

#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x38))

extern int vsprintf(char *out, const char *format, va_list args);

extern int L_10A4C8;
extern char L_227000[8][0x400];

char *Make__9ApeStringPCce(const char *format, ...)
{
    va_list args;

    L_10A4C8 = (L_10A4C8 + 1) & 7;
    va_start(args, format);
    vsprintf(L_227000[L_10A4C8], format, args);
    return L_227000[L_10A4C8];
}
