/* GCP_AnimGetTime__FP16GiantClankPlayer -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the animation time of the player's moby, or zero when no
 * animation is active.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1731E8.c.
 */

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    void *moby_260; /* 0x260 */
} GiantClankPlayer;

extern int GCP_AnimGetActive__FP16GiantClankPlayer(GiantClankPlayer *self);
extern float MOBY_GetMobyAnimTime__FPC4Moby(void *moby);

float GCP_AnimGetTime__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    if (GCP_AnimGetActive__FP16GiantClankPlayer(self) == -1) return 0;
    return MOBY_GetMobyAnimTime__FPC4Moby(self->moby_260);
}
