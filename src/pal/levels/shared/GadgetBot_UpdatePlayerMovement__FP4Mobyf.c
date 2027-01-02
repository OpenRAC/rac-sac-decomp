/* GadgetBot_UpdatePlayerMovement__FP4Mobyf -- 512 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the player bot forward at its eased speed, slides it along the walls and
 * keeps it on the floor. A drop that is too deep takes it back to where it was.
 * The original code calls the wall collision without using its result.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PlayerControl {
    VEC3 facing;                    /* 0x00 */
    VEC3 wantedFacing;              /* 0x0C */
    float turnSpeed;                /* 0x18 */
    float unk_1C;                   /* 0x1C */
    float turnAngle;                /* 0x20 */
    char pad_24[0xC];
    float speed;                    /* 0x30 */
    float wantedSpeed;              /* 0x34 */
    float acceleration;             /* 0x38 */
    char pad_3C[0x24];
    float fallSpeed;                /* 0x60 */
    int onFloor;                    /* 0x64 */
} PlayerControl;

extern PlayerControl D_L04_003D2638;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct MoveParams {
    float acceleration;             /* 0x00 */
    float deceleration;             /* 0x04 */
    float maxAcceleration;          /* 0x08 */
} MoveParams;

extern MoveParams D_L04_002CCC30;

extern float sqrtf(float x);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
extern int GadgetBot_CollideWithWorld__FP4Mobyff(Moby *self, float radius, float height);
extern int GadgetBot_SmoothClampToFloor__FP4MobyPfT1(Moby *self, float *speed, float *distance);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float DistanceXZ(const VEC4 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return sqrtf(x * x + z * z);
}

void GadgetBot_UpdatePlayerMovement__FP4Mobyf(Moby *self, float maxDrop)
{
    PlayerControl *control = &D_L04_003D2638;
    VEC3 old;
    float drop;

    CopyVec3(&old, (VEC3 *)&self->matrix.pos);
    GU_AccelDescelFrameCorrect__FPffT0fff(&control->speed, control->wantedSpeed, &control->acceleration,
                                          D_L04_002CCC30.acceleration, D_L04_002CCC30.deceleration,
                                          D_L04_002CCC30.maxAcceleration);
    if (control->speed >= 0.01f) {
        float minRadius;

        AddScaled(&self->matrix.pos, &self->matrix.pos, &self->matrix.fwd, control->speed);
        minRadius = 0.15f;
        GadgetBot_CollideWithWorld__FP4Mobyff(self, *Max(&minRadius, &control->speed), 0.275f);
        control->speed = DistanceXZ(&self->matrix.pos, &old);
        if (control->speed > 10.0f * (1.0f / 50.0f))
            control->speed = 10.0f * (1.0f / 50.0f);
    }
    drop = 1000.0f;
    D_L04_003D2638.onFloor = GadgetBot_SmoothClampToFloor__FP4MobyPfT1(self, &D_L04_003D2638.fallSpeed, &drop);
    if (drop >= maxDrop) {
        D_L04_003D2638.onFloor = 1;
        CopyVec3((VEC3 *)&self->matrix.pos, &old);
        control->speed = 0.0f;
    }
}
