/* _errmsg_printf___FPCce -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats an error message, appends the recorded source position when there is
 * one, and hands the text to the installed error message handler.
 */

typedef void *va_list;
#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x38))

typedef void (*ProcessErrmsgFunc)(const char *expression, const char *message);

extern ProcessErrmsgFunc G_pProcessErrmsgFunc;
extern char D_FE_001BEE48[0x400];       /* the formatted message */
extern const char *D_FE_001086B4;       /* failed expression, 0 without a position */
extern const char *D_FE_001E14E8;
extern const char *D_FE_001E14EC;
extern int D_FE_001E14F0;
extern const char *D_FE_001E14F4;
extern const char D_FE_00124CA8[];

extern int vsnprintf(char *out, unsigned int size, const char *format, va_list args);
extern int snprintf(char *out, unsigned int size, const char *format, ...);

void _errmsg_printf___FPCce(const char *format, ...)
{
    va_list args;
    int length;

    if (G_pProcessErrmsgFunc == 0)
        return;
    va_start(args, format);
    length = vsnprintf(D_FE_001BEE48, 0x3FF, format, args);
    if (length < 0)
        return;
    if (D_FE_001086B4 != 0)
        snprintf(D_FE_001BEE48 + length, 0x3FF - length, D_FE_00124CA8, D_FE_001E14E8,
                 D_FE_001E14EC, D_FE_001E14F0, D_FE_001E14F4);
    else if (length == 0)
        return;
    D_FE_001BEE48[0x3FF] = 0;
    G_pProcessErrmsgFunc(D_FE_001086B4, D_FE_001BEE48);
    D_FE_001086B4 = 0;
}
