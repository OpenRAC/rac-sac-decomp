/* ArenaMLP_GetLandingPos__FP4VEC3P4MobyPC4VEC3 -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the free landing point nearest to a position, marks it as taken and
 * returns its index, or -1 when none is close enough.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct LandingState {
    unsigned char taken[24];        /* 0x00 */
} LandingState;

typedef struct LandingParams {
    struct Moby *points[24];        /* 0x00 */
} LandingParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    LandingParams *params;          /* 0x54 */
    LandingState *state;            /* 0x58 */
} Moby;

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int ArenaMLP_GetLandingPos__FP4VEC3P4MobyPC4VEC3(VEC3 *out, Moby *self, const VEC3 *target)
{
    LandingParams *params = self->params;
    LandingState *state = self->state;
    unsigned int best = 500 * 500;
    int found = -1;
    unsigned int i;

    for (i = 0; i < 24; i++) {
        if (!state->taken[i]) {
            unsigned int distance = (unsigned int)DistanceSquaredXZ(&params->points[i]->pos, target);

            if (distance < best) {
                best = distance;
                found = i;
            }
        }
    }
    if (found != -1) {
        Copy(out, &params->points[found]->pos);
        state->taken[found] = 1;
    }
    return found;
}
