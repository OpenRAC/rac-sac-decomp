/* HIT_exists__FPCc -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a file can be opened. The result of closing it is not used.
 */

extern const char D_FE_00124CA0[];
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern int HIT_fclose__FPi(int *file);

int HIT_exists__FPCc(const char *name)
{
    int *file = HIT_fopen_easy__FPCcT0(name, D_FE_00124CA0);

    if (file == 0) {
        return 0;
    }
    HIT_fclose__FPi(file);
    return 1;
}
