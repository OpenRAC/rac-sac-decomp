/* ZillaBotMissile_DestroyAll__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes every live missile: one in mode 1 vanishes, any other blows up.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

extern MobyType *D_L05_0020380C;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ZillaBotMissile_Aspldoe__FP4Moby(Moby *self);

void ZillaBotMissile_DestroyAll__Fv(void)
{
    Moby *moby = D_L05_0020380C->mobys;
    Moby *end = moby + D_L05_0020380C->numMobys;

    for (; moby != end; moby++) {
        if (moby->flags & 1) {
            if (moby->mode == 1) {
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            } else {
                ZillaBotMissile_Aspldoe__FP4Moby(moby);
            }
        }
    }
}
