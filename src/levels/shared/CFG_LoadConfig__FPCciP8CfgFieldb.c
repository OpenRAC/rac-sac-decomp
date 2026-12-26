/* CFG_LoadConfig__FPCciP8CfgFieldb -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a configuration file line by line and lets each line fill the given fields.
 * Returns whether the file was read without error. The retail code also contains an
 * empty loop over the fields at the end.
 */

typedef struct CfgField CfgField;
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern int HIT_fclose__FPi(int *file);
extern int HIT_ferror__FPi(int *file);
extern char *HIT_fgets__FPciPi(char *line, int size, int *file);
extern void func_FE_042328(char *line, int count, CfgField *fields, int flag);
extern const char D_FE_00124AE8[];
extern const char *D_FE_001C1480;

/* name of the file being parsed */
extern int D_FE_001C1484;

/* line being parsed */

unsigned char CFG_LoadConfig__FPCciP8CfgFieldb(const char *name, int count, CfgField *fields, int flag)
{
    char line[0x200];
    int loaded = 0;
    int *file;
    int i;

    file = HIT_fopen_easy__FPCcT0(name, D_FE_00124AE8);
    if (file != 0) {
        D_FE_001C1480 = name;
        for (D_FE_001C1484 = 1; HIT_fgets__FPciPi(line, sizeof(line), file) != 0; D_FE_001C1484++) {
            func_FE_042328(line, count, fields, flag);
        }
        if (!HIT_ferror__FPi(file)) {
            for (i = 0; i < count; i++) {
            }
            loaded = 1;
        }
    }
    if (file != 0) {
        HIT_fclose__FPi(file);
    }
    return loaded;
}
