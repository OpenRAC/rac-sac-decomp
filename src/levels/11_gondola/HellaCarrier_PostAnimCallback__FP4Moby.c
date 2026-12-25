/* HellaCarrier_PostAnimCallback__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the world matrix of the carrier's first bone in its state.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct HellaCarrierState {
    char pad_00[0x50];
    MATRIX4 bone;                   /* 0x50 */
} HellaCarrierState;

typedef struct Moby {
    char pad_00[0x58];
    HellaCarrierState *state;       /* 0x58 */
} Moby;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out,
                                                            unsigned int bone, int a, int b);

void HellaCarrier_PostAnimCallback__FP4Moby(Moby *self)
{
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &self->state->bone, 0, 1, 0);
}
