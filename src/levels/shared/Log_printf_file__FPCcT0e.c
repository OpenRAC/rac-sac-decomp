/* Log_printf_file__FPCcT0e -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a formatted message to a log file: returns -1 for missing
 * arguments, 0 when the file cannot be opened and 1 on success.
 */

typedef char *va_list;

#define va_start(AP, LASTARG) (AP = ((va_list)__builtin_next_arg(LASTARG) - 0x30))

extern const char D_FE_00124CC8[];

extern int vsnprintf(char *out, unsigned int size, const char *format, va_list args);
extern int *HIT_fopen_easy__FPCcT0(const char *path, const char *mode);
extern int HIT_fprintf__FPiPCce(int *file, const char *format, ...);
extern int HIT_fclose__FPi(int *file);

int Log_printf_file__FPCcT0e(const char *path, const char *format, ...)
{
    char text[0x400];
    va_list args;
    int *file;
    int result;

    if (path == 0 || format == 0)
        return -1;
    va_start(args, format);
    vsnprintf(text, sizeof(text) - 1, format, args);
    text[sizeof(text) - 1] = 0;
    file = HIT_fopen_easy__FPCcT0(path, D_FE_00124CC8);
    if (!file)
        result = 0;
    else {
        HIT_fprintf__FPiPCce(file, text);
        HIT_fclose__FPi(file);
        result = 1;
    }
    return result;
}
