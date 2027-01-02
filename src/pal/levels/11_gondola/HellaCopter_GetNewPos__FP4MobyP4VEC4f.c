/* HellaCopter_GetNewPos__FP4MobyP4VEC4f -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Eases the speed of the helicopter towards the wanted one and moves its position
 * along the path.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef VEC4 QUAT;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xE];
    unsigned char type;             /* 0x16 */
} Curve;

typedef struct HellaCopterParams {
    Curve *path;                    /* 0x00 */
} HellaCopterParams;

typedef struct HellaCopterState {
    VEC3 pathPos;                   /* 0x00 */
    QUAT rotation;                  /* 0x0C */
    float speed;                    /* 0x1C */
    float acceleration;             /* 0x20 */
    float turnSpeed;                /* 0x24 */
    char pad_28[4];
    unsigned char unk_2C;           /* 0x2C */
    unsigned char pathIndex;        /* 0x2D */
    char pad_2E[2];
    int sound;                      /* 0x30 */
} HellaCopterState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    HellaCopterParams *params;      /* 0x54 */
    HellaCopterState *state;        /* 0x58 */
} Moby;

extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *pathPos,
    const Curve *curve, unsigned char *index, float speed, float smoothing, int loop,
    VEC3 *direction, float *distance, int unk);

static __inline__ void CopyVector4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Critically damped spring: decay is exp(-stiffness). */
static __inline__ void DampedSpring(float *value, float *speed, float target, float stiffness,
                                    float decay)
{
    float offset = *value - target;
    float rate = (*speed + offset * stiffness) * decay;
    float next = rate + offset * decay;

    *value = next + target;
    *speed = rate - next * stiffness;
}

void HellaCopter_GetNewPos__FP4MobyP4VEC4f(Moby *self, VEC4 *pos, float targetSpeed)
{
    HellaCopterState *state = self->state;
    const Curve *path = self->params->path;

    DampedSpring(&state->speed, &state->acceleration, targetSpeed, 4.0f * (1.0f / 50.0f), 0.93550688f);
    CopyVector4(pos, &self->pos);
    GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(pos, &state->pathPos,
        path, &state->pathIndex, state->speed, 1.2f, 1, 0, 0, 1);
}
