/* GCP_AnimIsLooping__FP16GiantClankPlayer -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the active animation loops. Returns 0 when none is active.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSHIP_AnimIsLooping__Fv.c.
 */

typedef struct Moby {
    char pad_00[0x48];
    char *anims;                    /* 0x48 */
    char pad_4C[0x64 - 0x4C];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} GiantClankPlayer;

extern int GCP_AnimGetActive__FP16GiantClankPlayer(GiantClankPlayer *self);
extern int ANIM_IsLooping__FP13ANIM_Instance(char *anim);

int GCP_AnimIsLooping__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    Moby *moby;
    unsigned int offset;

    if (GCP_AnimGetActive__FP16GiantClankPlayer(self) == -1) {
        return 0;
    }
    moby = self->moby;
    offset = (moby->flags >> 3) & 0x20;
    return ANIM_IsLooping__FP13ANIM_Instance(moby->anims + (offset + 0x48));
}
