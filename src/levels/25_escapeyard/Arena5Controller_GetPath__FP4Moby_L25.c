/* Arena5Controller_GetPath__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reserves the free escape path whose first point is nearest to a moby and
 * returns it, or 0 when every path is taken.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Curve {
    int field_00;                   /* 0x00 */
    VEC3 *points;                   /* 0x04 */
} Curve;

typedef struct ControllerParams {
    char pad_00[0xA8];
    Curve *paths[12];               /* 0xA8 */
} ControllerParams;

typedef struct ControllerState {
    char pad_00[0x14];
    unsigned char pathTaken[12];    /* 0x14 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    ControllerParams *params;       /* 0x54 */
    ControllerState *state;         /* 0x58 */
} Moby;

extern Moby *D_L25_0029977C;

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 d;

    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

Curve *Arena5Controller_GetPath__FP4Moby(Moby *self)
{
    ControllerParams *params = D_L25_0029977C->params;
    ControllerState *state = D_L25_0029977C->state;
    VEC3 pos;
    float nearest = 9999.99f;
    int best = -1;
    int i;

    CopyVector(&pos, &self->pos);
    for (i = 0; i < 12; i++) {
        if (params->paths[i] != 0 && !state->pathTaken[i]) {
            float distance = DistanceSquared(&pos, params->paths[i]->points);

            if (distance < nearest) {
                nearest = distance;
                best = i;
            }
        }
    }
    if (best != -1) {
        state->pathTaken[best] = 1;
        return params->paths[best];
    }
    return 0;
}
