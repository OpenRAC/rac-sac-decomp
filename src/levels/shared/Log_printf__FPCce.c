/* Log_printf__FPCce -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Formats a message into a 1 KiB buffer and writes it to the log file.
 */

typedef void *va_list;
#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x38))

extern int vsnprintf(char *buffer, unsigned int size, const char *format, va_list args);
extern void Log_printf_file__FPCcT0e(const char *log, const char *message);
extern char D_FE_001086B8;

int Log_printf__FPCce(const char *format, ...)
{
    char buffer[0x400];
    va_list args;

    va_start(args, format);
    vsnprintf(buffer, 0x3FF, format, args);
    buffer[0x3FF] = 0;
    Log_printf_file__FPCcT0e(&D_FE_001086B8, buffer);
    return 1;
}
