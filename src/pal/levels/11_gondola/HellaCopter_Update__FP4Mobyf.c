/* HellaCopter_Update__FP4Mobyf -- 744 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the helicopter: it follows its path, hovers, or turns to its target and
 * fires six rockets from one side when it faces it. The side changes on every
 * update of that mode, whether it fired or not. The rocket that each launch
 * returns is not used, and neither is the time step passed in.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    float *action;                  /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct HellaCopterParams {
    Curve *curve;                   /* 0x00 */
} HellaCopterParams;

typedef struct HellaCopterState {
    char pad_00[0x28];
    Moby *target;                   /* 0x28 */
    unsigned char side;             /* 0x2C */
    unsigned char point;            /* 0x2D */
    unsigned char nextMode;         /* 0x2E */
} HellaCopterState;

struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    HellaCopterParams *params;      /* 0x54 */
    HellaCopterState *state;        /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
};

extern int D_L11_002C5610[12];

extern void HellaCopter_MoveAlongPath__FP4Mobyf(Moby *self, float speed);
extern void HellaCopter_GetNewPos__FP4MobyP4VEC4f(Moby *self, VEC4 *pos, float speed);
extern void HellaCopter_UpdateOrientation__FP4MobyPC4VEC3(Moby *self, const VEC3 *target);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out,
                                                     unsigned int bone, int a, int b);
extern Moby *TrackingRocket_Launch__FP4VEC3T0P4Moby(VEC3 *pos, VEC3 *direction, Moby *target);
extern float sqrtf(float x);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *v)
{
    float inv = 1.0f / Length(v);

    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

void HellaCopter_Update__FP4Mobyf(Moby *self, float dt)
{
    HellaCopterParams *params = self->params;
    HellaCopterState *state = self->state;

    switch (self->mode) {
    case 1: {
        unsigned char point = state->point;
        unsigned char reached;

        HellaCopter_MoveAlongPath__FP4Mobyf(self, 20.0f * (1.0f / 50.0f));
        reached = state->point;
        if (point != reached) {
            float *action = params->curve->points[reached].action;

            if (action != 0) {
                if (*action == 0.0f)
                    self->mode = 2;
                else if (*action == 1.0f)
                    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    }
    case 2:
        HellaCopter_MoveAlongPath__FP4Mobyf(self, 0.0f);
        break;
    case 3: {
        VEC3 direction;

        HellaCopter_GetNewPos__FP4MobyP4VEC4f(self, &self->pos, 0.0f);
        HellaCopter_UpdateOrientation__FP4MobyPC4VEC3(self, (VEC3 *)&state->target->pos);
        Sub(&direction, (VEC3 *)&state->target->pos, (VEC3 *)&self->pos);
        Normalize(&direction);
        if (Dot((VEC3 *)&self->forward, &direction) > 0.98f) {
            unsigned char i;

            self->mode = state->nextMode;
            for (i = 0; i < 6; i++) {
                VEC3 muzzle;
                unsigned char rocket = state->side ? i : i + 6;

                MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &muzzle, D_L11_002C5610[rocket], 1,
                                                         0);
                TrackingRocket_Launch__FP4VEC3T0P4Moby(&muzzle, (VEC3 *)&self->forward,
                                                      state->target);
                self->drawFlags |= 1 << (rocket + 1);
            }
        }
        state->side ^= 1;
        break;
    }
    }
}
