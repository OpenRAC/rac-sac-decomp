/* CuffLinkBomb_ForceDelayedWithOrientation__FP4MobyPC7MATRIX4 -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the bomb go off a little later, with the given orientation at the place
 * where the bomb is now.
 */

typedef struct VEC4 {
    float x, y, z, w;               /* 0x00 */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[6];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    void *state;                    /* 0x58 */
} Moby;

typedef struct CuffLinkBombState {
    char pad_00[0x88];
    unsigned char delayed;          /* 0x88 */
    char pad_89[0xC7];
    MATRIX4 blastMatrix;            /* 0x150 */
    unsigned char hasOrientation;   /* 0x190 */
} CuffLinkBombState;

static __inline__ void CopyVec(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Copies the three axes and clears the rest, except for the position. */
static __inline__ void CopyRotation(MATRIX4 *out, const MATRIX4 *in)
{
    CopyVec(&out->row[0], &in->row[0]);
    CopyVec(&out->row[1], &in->row[1]);
    CopyVec(&out->row[2], &in->row[2]);
    out->row[0].w = 0.0f;
    out->row[1].w = 0.0f;
    out->row[2].w = 0.0f;
    out->row[3].w = 1.0f;
}

void CuffLinkBomb_ForceDelayedWithOrientation__FP4MobyPC7MATRIX4(Moby *self, const MATRIX4 *orientation)
{
    CuffLinkBombState *state = self->state;

    state->delayed = 1;
    state->hasOrientation = 1;
    CopyRotation(&state->blastMatrix, orientation);
    CopyVec(&state->blastMatrix.row[3], &self->matrix.row[3]);
    self->phase = 1;
}
