/* PostAnimCallback__10FistStreakP4Moby -- 1096 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the ribbon of a streak with its moby and, once the chop has begun, adds
 * the joints of this frame along an arc around one of the moby's axes.
 * The rotation is first set to the identity, which is overwritten before it is read.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

/* A ribbon group whose joints are relative to a position. */
typedef struct RIBBON_Linear2DFlatLocalPosGroup {
    char pad_00[0x1C];
    VEC3 origin;                    /* 0x1C */
} RIBBON_Linear2DFlatLocalPosGroup;

typedef struct RIBBON_Linear2DFLPPoint {
    VEC3 pos;                       /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    VEC3 center;                    /* 0x18 */
    float u;                        /* 0x24 */
    float alpha;                    /* 0x28 */
} RIBBON_Linear2DFLPPoint;

typedef struct FistStreak {
    char pad_00[0x10];
    int time;                       /* 0x10 */
    int chop;                       /* 0x14 */
    char pad_18[8];
    RIBBON_Linear2DFlatLocalPosGroup ribbon;    /* 0x20 */
} FistStreak;

typedef struct RIBBON_Linear2DSettings RIBBON_Linear2DSettings;

typedef struct FistStreakChop {
    int anim;                       /* 0x00 */
    float startTime;                /* 0x04 */
    float startAngle;               /* 0x08 */
    float stepAngle;                /* 0x0C */
    unsigned int duration;          /* 0x10 */
    unsigned int joints;            /* 0x14 */
    VEC3 drift;                     /* 0x18 */
    float radius;                   /* 0x24 */
    const RIBBON_Linear2DSettings *settings;    /* 0x28 */
    unsigned char aroundUp;         /* 0x2C */
    char pad_2D[3];
} FistStreakChop;

extern FistStreakChop g_FistStreak_chop[4];
extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *out, float angle, const VEC3 *axis);
extern void Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(VEC3 *out, const QUAT *q, const VEC3 *in);
extern void RIBBON_EmitJoint__FP32RIBBON_Linear2DFlatLocalPosGroupPC23RIBBON_Linear2DFLPPointb(
    RIBBON_Linear2DFlatLocalPosGroup *group, const RIBBON_Linear2DFLPPoint *point, int last);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Ratio(float part, float whole)
{
    return part / whole;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float s)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

/* Gives a vector the length wanted. */
static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    Scale(out, in, length / Length(in));
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

/* Brings an angle back between two limits a full turn apart. */
static __inline__ float WrapAngle(float angle, float low, float high)
{
    if (angle < low)
        angle = high - (low - angle);
    else if (angle > high)
        angle = angle - high + low;
    return angle;
}

void PostAnimCallback__10FistStreakP4Moby(FistStreak *self, Moby *moby)
{
    VEC3 previous;
    VEC3 arm;
    QUAT rotation;
    VEC3 velocity;
    RIBBON_Linear2DFLPPoint point;
    float angle;
    unsigned int i;

    Copy3(&self->ribbon.origin, (const VEC3 *)&moby->matrix.row[3]);
    if (self->chop == -1)
        return;
    if (g_FistStreak_chop[self->chop].duration < self->time)
        return;
    if (MOBY_GetMobyAnimTime__FPC4Moby(moby) < g_FistStreak_chop[self->chop].startTime)
        return;
    Copy3(&arm, (const VEC3 *)&moby->matrix.row[2]);
    SetLength(&arm, &arm, g_FistStreak_chop[self->chop].radius);
    SetIdentity(&rotation);
    angle = WrapAngle(g_FistStreak_chop[self->chop].stepAngle * self->time
                      + g_FistStreak_chop[self->chop].startAngle,
                      -3.1415927410125732f, 3.1415927410125732f);
    if (g_FistStreak_chop[self->chop].aroundUp) {
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&rotation, angle,
                                                   (const VEC3 *)&moby->matrix.row[1]);
        Copy3(&previous, &arm);
        Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&arm, &rotation, &previous);
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&rotation,
                                                   g_FistStreak_chop[self->chop].stepAngle,
                                                   (const VEC3 *)&moby->matrix.row[1]);
    } else {
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&rotation, angle,
                                                   (const VEC3 *)&moby->matrix.row[0]);
        Copy3(&previous, &arm);
        Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&arm, &rotation, &previous);
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&rotation,
                                                   g_FistStreak_chop[self->chop].stepAngle,
                                                   (const VEC3 *)&moby->matrix.row[0]);
    }
    for (i = self->time; i < self->time + g_FistStreak_chop[self->chop].joints; i++) {
        float t;

        Subtract(&velocity, &arm, &previous);
        Copy3(&previous, &arm);
        t = Ratio((float)(i + 2), 18.0f);
        Copy3(&point.center, &arm);
        Add(&arm, &arm, &g_FistStreak_chop[self->chop].drift);
        Copy3(&point.velocity, &velocity);
        Copy3(&point.pos, &arm);
        point.u = t;
        point.alpha = t;
        RIBBON_EmitJoint__FP32RIBBON_Linear2DFlatLocalPosGroupPC23RIBBON_Linear2DFLPPointb(
            &self->ribbon, &point, 0);
        Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&arm, &rotation, &previous);
    }
    self->time += 6;
}
