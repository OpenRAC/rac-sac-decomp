/* Log_add__FPCcT0 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a log file, appends one formatted line with the given text, and
 * closes the file. Returns -1 for missing arguments, 0 when the file could
 * not be opened, and 1 after the line was written.
 */

extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern int HIT_fprintf__FPiPCce(int *file, const char *format, ...);
extern int HIT_fclose__FPi(int *file);

extern char D_FE_00124CC8[];
extern char D_FE_00124CD0[];

int Log_add__FPCcT0(const char *name, const char *text)
{
    int *file;

    if (name == 0 || text == 0) {
        return -1;
    }
    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124CC8);
    if (file != 0) {
        HIT_fprintf__FPiPCce(file, D_FE_00124CD0, text);
        HIT_fclose__FPi(file);
        return 1;
    }
    return 0;
}
