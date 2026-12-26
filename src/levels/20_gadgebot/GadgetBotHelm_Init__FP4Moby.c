/* GadgetBotHelm_Init__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches the helmet with its default speed and clears its counter.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct HelmState {
    char pad_00[0xC4];
    int unk_C4;                     /* 0xC4 */
} HelmState;

typedef struct Moby {
    char pad_00[0x58];
    HelmState *state;               /* 0x58 */
} Moby;

extern void GadgetBotHelm_Launch__FP4MobyfPC4VEC3(Moby *moby, float speed, const VEC3 *direction);

int GadgetBotHelm_Init__FP4Moby(Moby *self)
{
    HelmState *state = self->state;

    GadgetBotHelm_Launch__FP4MobyfPC4VEC3(self, -0.1f, 0);
    state->unk_C4 = 0;
    return 1;
}
