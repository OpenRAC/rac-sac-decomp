/* NightWatchmanStatic_TypePostReset__FP8MobyType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the moby pool of a moby type and destroys the moby referenced by
 * the secondary record of each in-use slot, when that reference is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MOBY_DestroyAllByType__FP8MobyType.c.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *sub54; /* 0x54 */
    char pad_58[0x0C];
    unsigned int flags; /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    int numMobys; /* 0x3C */
} MobyType;

typedef struct MobySub {
    char pad_00[0x04];
    Moby *target; /* 0x04 */
} MobySub;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void NightWatchmanStatic_TypePostReset__FP8MobyType(MobyType *self)
{
    Moby *moby;
    Moby *end;
    MobySub *sub;
    Moby *target;

    end = self->mobys + self->numMobys;
    for (moby = self->mobys; moby != end; moby++) {
        sub = (MobySub *)moby->sub54;
        if (moby->flags & 1) {
            target = sub->target;
            if (target != 0) {
                MOBY_DestroyMoby__FP4MobybN21(target, 0, 0, 1);
            }
        }
    }
}
