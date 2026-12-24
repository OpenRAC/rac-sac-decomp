/* DamSponge_KillAnyAttacks__Fv -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every active sponge that is not in mode 2.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    int flags;                      /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

extern MobyType *D_L27_0020BAA8;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void DamSponge_KillAnyAttacks__Fv(void)
{
    unsigned int i;

    for (i = 0; i < D_L27_0020BAA8->numMobys; i++) {
        Moby *moby = &D_L27_0020BAA8->mobys[i];

        if ((moby->flags & 7) == 1 && moby->mode != 2) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    }
}
