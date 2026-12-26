/* electricXplo_Update__FP4Mobyf -- 744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the electric explosion is near the middle of the view, updates its
 * streams, turns it and emits particles toward the camera. Then its emit time
 * and its life are lowered by one, and the moby is destroyed when life runs out.
 * As in the retail code, the camera flag is tested twice: once to see whether
 * there is a camera matrix and once more to fetch it.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16A780.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x20];
    VEC3 forward;       /* 0x20 */
    char pad_2C[4];
    VEC3 pos;           /* 0x30 */
    char pad_3C[4];
} MATRIX4;

typedef struct {
    char pad_00[0x138];
    float life;         /* 0x138 */
    int angle;          /* 0x13C */
} ElectricXploParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;           /* 0x30 */
    char pad_3C[0x18];
    ElectricXploParams *params; /* 0x54 */
    char pad_58[0x18];
    float emitTime;     /* 0x70 */
} Moby;

typedef struct {
    VEC3 center;        /* 0x00 */
    float field_0C;     /* 0x0C */
    float field_10;     /* 0x10 */
    VEC3 axis;          /* 0x14 */
    float minCosine;    /* 0x20 */
    const void *config; /* 0x24 */
} STREAK_ConeEmitter;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern int D_L03_002954D0;
extern const char D_L03_002D6EC0[];

extern float sqrtf(float x);
extern void electricXplo_UpdateStreams__FP4Mobyf(Moby *moby, float step);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int count, float a, float b);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Neg(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Mad(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (squared < 9.53674316e-07f) {
        return;
    }
    length = sqrtf(squared);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

void electricXplo_Update__FP4Mobyf(Moby *moby, float step)
{
    ElectricXploParams *params = moby->params;
    const MATRIX4 *view;
    VEC3 delta;

    if (GetCameraMatrix()) {
        view = GetCameraMatrix();
    } else {
        view = &g_identityMatrix;
    }
    Sub(&delta, &moby->pos, &view->pos);
    Normalize(&delta);
    if (Dot(&delta, &view->forward) > 0.875f) {
        electricXplo_UpdateStreams__FP4Mobyf(moby, step);
        params->angle -= 150;
        if (params->angle < 0) {
            params->angle = 0x800 - params->angle;
        }
        if (D_L03_002954D0 >= 0 && moby->emitTime > 0.0f) {
            VEC3 back;
            STREAK_ConeEmitter emitter;
            VEC3 position;

            Neg(&back, &delta);
            Mad(&position, &moby->pos, &back, 0.2f);
            Copy(&emitter.center, &position);
            emitter.field_0C = 0.5f;
            emitter.field_10 = 0.55f;
            Copy(&emitter.axis, &back);
            emitter.minCosine = 0.1f;
            emitter.config = D_L03_002D6EC0;
            EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_002954D0, &emitter, 2, 0.0f, 0.0f);
        }
    }
    moby->emitTime -= 1.0f;
    params->life -= 1.0f;
    if (params->life < 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
