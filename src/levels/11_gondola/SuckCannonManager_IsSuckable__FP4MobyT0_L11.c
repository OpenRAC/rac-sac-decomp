/* SuckCannonManager_IsSuckable__FP4MobyT0 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1B5480.c (commit 3470a58cb).
 */

extern int SuckCannonManager_AlreadySucked__FP4MobyT0(char *obj, int id);

static __inline__ int NotAlreadySucked(char *obj, char *record)
{
    return SuckCannonManager_AlreadySucked__FP4MobyT0(obj, (int)record) == 0;
}

long long SuckCannonManager_IsSuckable__FP4MobyT0(char *obj, char *record)
{
    char *nested = *(char **)(record + 0x40);
    char *entry = *(char **)(nested + 0x10);
    long long suckable = 0;
    if ((*(unsigned int *)(entry + 0x3C) & 4) != 0) {
        suckable = NotAlreadySucked(obj, record);
    }
    return suckable;
}
