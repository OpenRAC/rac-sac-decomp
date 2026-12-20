/* func_FE_0D5F18 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1EB5B0.c (commit 3470a58cb).
 */

extern void *memset(unsigned char *, int, int);

extern int D_FE_002564A8;
extern char D_FE_00256498[];
extern char D_FE_002564B0[];

char *func_FE_0D5F18(void) {
    if (D_FE_002564A8 == 0) {
        D_FE_002564A8 = 1;
        memset((unsigned char *)D_FE_00256498, 0, 16);
        *(char **)(D_FE_00256498 + 4) = D_FE_002564B0;
    }
    return D_FE_00256498;
}
