/* A5Spotlight_Alert__FP4MobyP4VEC3 -- 56 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the spotlight into its alert mode, aimed at the given position, and
 * starts its timer.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SpotlightState {
    char pad_00[0x54];
    VEC3 target;            /* 0x54 */
} SpotlightState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    SpotlightState *state;  /* 0x58 */
    char pad_5C[0x14];
    float timer;            /* 0x70 */
} Moby;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void A5Spotlight_Alert__FP4MobyP4VEC3(Moby *moby, VEC3 *target)
{
    SpotlightState *state = moby->state;

    CopyVec3(&state->target, target);
    moby->timer = 250.0f;
    moby->mode = 2;
}
