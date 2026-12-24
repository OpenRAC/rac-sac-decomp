/* DamSponge_PauseAll__FbP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears two flags of every sponge whose low three flag bits are not 1; the
 * given one keeps its own. The saved flags start at 1 even when there is none to
 * keep: the original does this too, although the values are then never read.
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

typedef struct DamSpongeGlobals {
    MobyType *type;                 /* 0x00 */
} DamSpongeGlobals;

extern DamSpongeGlobals D_L27_0020BAA8;

static __inline__ void SetPaused(Moby *moby, int flag800, int flag10)
{
    moby->flags = (moby->flags & ~0x800) | (flag800 << 11);
    moby->flags = (moby->flags & ~0x10) | (flag10 << 4);
}

void DamSponge_PauseAll__FbP4Moby(int pause, Moby *except)
{
    int flag10 = 1;
    int flag800 = 1;
    unsigned int i;

    if (except != 0) {
        flag800 = (except->flags >> 11) & 1;
        flag10 = (except->flags >> 4) & 1;
    }
    for (i = 0; i < D_L27_0020BAA8.type->numMobys; i++) {
        Moby *moby = &D_L27_0020BAA8.type->mobys[i];

        if ((moby->flags & 7) != 1) {
            SetPaused(moby, pause & 1, pause & 1);
        }
    }
    if (except != 0) {
        SetPaused(except, flag800, flag10);
    }
}
