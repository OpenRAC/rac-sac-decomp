/* Log_erase__FPCc -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties a log file by opening it for writing and closing it again. Returns -1 without
 * a name, 0 when the file cannot be opened and 1 on success.
 */

extern const char D_FE_00124CC0[];
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern int HIT_fclose__FPi(int *file);

int Log_erase__FPCc(const char *name)
{
    int *file;

    if (name == 0) {
        return -1;
    }
    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124CC0);
    if (file == 0) {
        return 0;
    }
    HIT_fclose__FPi(file);
    return 1;
}
