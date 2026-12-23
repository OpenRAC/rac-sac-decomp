/* Alert_CheckAlerted__FP4MobyP4VEC3 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the moby has been alerted and, if so, optionally returns the
 * position that alerted it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AlertState {
    int level;      /* 0x00 negative while not alerted */
    VEC3 position;  /* 0x04 */
} AlertState;

typedef struct Moby {
    char pad_00[0x58];
    AlertState *state;  /* 0x58 */
} Moby;

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *moby, VEC3 *position)
{
    AlertState *state = moby->state;
    int alerted = state->level >= 0;

    if (alerted && position != 0) {
        CopyVec(position, &state->position);
    }
    return alerted;
}
