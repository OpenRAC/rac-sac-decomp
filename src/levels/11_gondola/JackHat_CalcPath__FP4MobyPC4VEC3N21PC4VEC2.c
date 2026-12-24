/* JackHat_CalcPath__FP4MobyPC4VEC3N21PC4VEC2 -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the curve of the hat from a start point and tangent to an end point and
 * direction, the step it takes past the end, and its rotation along the start tangent.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Cubic { float a, b, c, d; } Cubic;
typedef struct Cubic3D { Cubic x, y, z; } Cubic3D;

/* What a thrown hat keeps. */
typedef struct JackHat {
    Cubic3D path;               /* 0x00 */
    VEC2 endStep;               /* 0x30 */
    char ribbon[0x1C];          /* 0x38 */
    struct Moby *target;        /* 0x54 */
    struct Moby *owner;         /* 0x58 */
    float height;               /* 0x5C */
    float field_60;             /* 0x60 */
    float speed;                /* 0x64 */
    float timeScale;            /* 0x68 */
    float field_6C;             /* 0x6C */
    int leadTime;               /* 0x70 */
    int sound;                  /* 0x74 */
    VEC3 axis;                  /* 0x78 */
    float rotation[4];          /* 0x84 */
    int life;                   /* 0x94 */
} JackHat;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x04];
    struct MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x0D];
    void *params;               /* 0x54 */
    JackHat *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct Basis { VEC3 up, left, forward; } Basis;

extern const float D_L11_002C5A90[];
extern const float D_L11_002C5A70[];
extern float sqrtf(float x);
extern void MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(Cubic3D *out, const VEC3 *start, const VEC3 *startTangent, const VEC3 *end, const VEC3 *endTangent);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(void *dst, const Basis *src);

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

/* Completes a basis from its forward direction. */
static __inline__ void LookAlongForward(Basis *basis)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&basis->up, &basis->left, &basis->forward);
}

void JackHat_CalcPath__FP4MobyPC4VEC3N21PC4VEC2(Moby *moby, const VEC3 *start, const VEC3 *startTangent, const VEC3 *end, const VEC2 *endDir)
{
    VEC3 endTangent;
    Basis basis;
    JackHat *hat = moby->state;
    float reach = D_L11_002C5A90[moby->mode];
    float rate;

    endTangent.x = reach * endDir->x;
    endTangent.y = -6.0f;
    endTangent.z = reach * endDir->y;
    rate = D_L11_002C5A70[moby->mode] * hat->speed;
    hat->endStep.x = rate * endTangent.x;
    hat->endStep.y = rate * endTangent.z;
    MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(&hat->path, start, startTangent, end, &endTangent);
    Normalize(&basis.forward, startTangent);
    LookAlongForward(&basis);
    Copy(&hat->axis, &basis.forward);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(hat->rotation, &basis);
}
