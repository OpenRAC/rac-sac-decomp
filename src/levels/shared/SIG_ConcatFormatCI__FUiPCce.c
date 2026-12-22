/* SIG_ConcatFormatCI__FUiPCce -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats a string and folds its characters, case-insensitively, into an
 * existing signature.
 */

typedef char *va_list;

#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x30))

extern int vsnprintf(char *out, unsigned int size, const char *format, va_list args);

extern unsigned int SIG_ConcatCI__FUiPCc(unsigned int signature, const char *text);

unsigned int SIG_ConcatFormatCI__FUiPCce(unsigned int signature, const char *format, ...)
{
    char text[0x100];
    va_list args;

    va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    return SIG_ConcatCI__FUiPCc(signature, text);
}
