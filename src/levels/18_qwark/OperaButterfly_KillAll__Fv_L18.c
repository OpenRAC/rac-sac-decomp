/* OperaButterfly_KillAll__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every living butterfly.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

/* The holder of the butterfly type of the level. */
typedef struct MobyTypeRef {
    MobyType *type;                 /* 0x00 */
} MobyTypeRef;

extern MobyTypeRef D_L18_002141E0;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void OperaButterfly_KillAll__Fv(void)
{
    unsigned int i;

    for (i = 0; i < D_L18_002141E0.type->numMobys; i++) {
        Moby *moby = &D_L18_002141E0.type->mobys[i];

        if ((moby->flags & 0x17) == 1)
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
