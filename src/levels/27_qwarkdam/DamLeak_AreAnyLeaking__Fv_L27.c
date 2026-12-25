/* DamLeak_AreAnyLeaking__Fv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Whether any live leak of the dam is leaking.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x3C - 0x10];
    unsigned int numMobys;      /* 0x3C */
} MobyType;

extern MobyType *D_L27_0020B918;

extern int DamLeak_IsLeaking__FP4Moby(Moby *moby);

int DamLeak_AreAnyLeaking__Fv(void)
{
    unsigned int i;

    if (D_L27_0020B918 == 0) {
        return 0;
    }
    for (i = 0; i < D_L27_0020B918->numMobys; i++) {
        Moby *moby = &D_L27_0020B918->mobys[i];

        if ((moby->flags & 1) && DamLeak_IsLeaking__FP4Moby(moby)) {
            return 1;
        }
    }
    return 0;
}
