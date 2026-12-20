/* GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the moby's animation duration divided by the per-animation
 * scale factor stored in the 16-byte table entry for the animation.
 */

struct GiantClankPlayer {
    unsigned char pad00[0x260];
    void *moby;                 /* 0x260 */
};

extern char D_L05_00238370[];
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(void *moby, unsigned int anim);

float GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(struct GiantClankPlayer *self, unsigned int anim)
{
    float scale = *(float *)(D_L05_00238370 + anim * 16);

    return MOBY_GetMobyAnimDuration__FPC4MobyUi(self->moby, anim) / scale;
}
