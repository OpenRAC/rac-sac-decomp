/* MOBY_DestroyAllByType__FP8MobyType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the moby pool of a moby type and destroys every slot that is in use.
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

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void MOBY_DestroyAllByType__FP8MobyType(MobyType *self)
{
    Moby *moby;
    Moby *end;

    end = self->mobys + self->numMobys;
    for (moby = self->mobys; moby != end; moby++) {
        if (moby->flags & 1) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    }
}
