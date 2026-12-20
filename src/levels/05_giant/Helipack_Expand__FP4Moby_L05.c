/* Helipack_Expand__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the helipack state is 0 or 3, sets it to 1, snaps the moby to
 * animation 2 and sets the animation speed in its sub-record to 2.0f.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17BC68.c.
 */

typedef struct {
    char pad_00[0x10];
    float f_10;             /* 0x10 */
} Sub;

typedef struct {
    char pad_00[0x45];
    unsigned char state;    /* 0x45 */
    char pad_46[2];
    Sub *sub;               /* 0x48 */
} Moby;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void Helipack_Expand__FP4Moby(Moby *self)
{
    if (self->state == 0 || self->state == 3) {
        self->state = 1;
        MOBY_SnapMobyAnim__FP4MobyUif(self, 2, 0.0f);
        self->sub->f_10 = 2.0f;
    }
}
