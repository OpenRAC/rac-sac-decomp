/* CupidArrow_DestroyAllHumansIMeanArrows__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every in-use moby in the arrow moby pool, if the pool exists.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MOBY_DestroyAllByType__FP8MobyType.c.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    int numMobys; /* 0x3C */
} MobyType;

extern MobyType *D_L07_0025B0B4;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void CupidArrow_DestroyAllHumansIMeanArrows__Fv(void)
{
    MobyType *self;
    Moby *moby;
    Moby *end;
    int count;

    self = D_L07_0025B0B4;
    if (self) {
        count = self->numMobys;
        moby = self->mobys;
        end = moby + count;
        for (; moby != end; moby++) {
            if (moby->flags & 1) {
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            }
        }
    }
}
