/* JackHat_Update__FP4Mobyf -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the hat along its curve, then on past the end of it, unless it hits something.
 * When the hat reaches the ground it starts a new path.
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

extern const float D_L11_002C5A70[];
extern float sqrtf(float x);
extern void MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(VEC3 *out, const Cubic3D *curve, float t);
extern float MU_EvaluateCubic__FPC4VEC4f(const Cubic *polynomial, float t);
extern int JackHat_Collide__FP4MobyPC4VEC3T1f(Moby *moby, const VEC3 *to, const VEC3 *dir, float distance);
extern void JackHat_Move__FP4MobyPC4VEC3T1b(Moby *moby, const VEC3 *to, const VEC3 *dir, int bounced);
extern int JackHat_NewEndDir__FP4MobyP4VEC2(Moby *moby, VEC2 *out);
extern void JackHat_CalcPath__FP4MobyPC4VEC3T1PC4VEC2(Moby *moby, const VEC3 *start, const VEC3 *startTangent, const VEC2 *endDir);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }

/* Moves a point on in the plane. */
static __inline__ void StepFlat(VEC3 *out, const VEC3 *from, const VEC2 *step)
{
    out->x = step->x + from->x;
    out->z = step->y + from->z;
}

/* Normalizes the vector and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, inv;

    if (lengthSq < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(lengthSq);
    inv = 1.0f / length;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return length;
}

void JackHat_Update__FP4Mobyf(Moby *moby, float dt)
{
    VEC3 to, dir;
    VEC2 endDir;
    JackHat *hat = moby->state;
    float distance;

    moby->timer += D_L11_002C5A70[moby->mode] * hat->speed;
    if (moby->timer < 1.0f) {
        MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(&to, &hat->path, moby->timer);
    } else {
        StepFlat(&to, &moby->pos, &hat->endStep);
        to.y = MU_EvaluateCubic__FPC4VEC4f(&hat->path.y, moby->timer);
    }
    Sub(&dir, &to, &moby->pos);
    distance = Normalize(&dir);
    if (JackHat_Collide__FP4MobyPC4VEC3T1f(moby, &to, &dir, distance))
        return;
    JackHat_Move__FP4MobyPC4VEC3T1b(moby, &to, &dir, 0);
    if (moby->timer >= 1.0f && to.y <= -0.2f) {
        if (JackHat_NewEndDir__FP4MobyP4VEC2(moby, &endDir))
            JackHat_CalcPath__FP4MobyPC4VEC3T1PC4VEC2(moby, &to, &dir, &endDir);
    }
}
