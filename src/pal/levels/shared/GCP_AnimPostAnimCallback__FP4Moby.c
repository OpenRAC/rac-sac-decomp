/* GCP_AnimPostAnimCallback__FP4Moby -- 3324 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * After the animation of Giant Clank: halves the size of the held moby at his hand and places it,
 * collides the fist, keeps the position of the head bone, and emits the exhaust of the two rockets
 * of the back pack or of the feet, depending on the game mode. The retail code also clears the
 * mirrored offset of the second rocket before it sets it, and copies the fourth components of the matrix
 * rows and of the scale to the object of the held moby although they are never set.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetFrom(AVec3 *out, const VEC4 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    SetFrom(Row(out, 0), &in->row[0]);
    SetFrom(Row(out, 1), &in->row[1]);
    SetFrom(Row(out, 2), &in->row[2]);
    SetFrom(Row(out, 3), &in->row[3]);
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const AMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. Without a scale, one class
   of nodes gets its scale set back to one. */
static __inline__ void PlaceObject(ApeObj *self, const MATRIX4 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix(&copy, world);
    CopyMatrix(&matrix, &copy);
    scale.v.x = Dot(Row(&matrix, 0), Row(&matrix, 0));
    scale.v.y = Dot(Row(&matrix, 1), Row(&matrix, 1));
    scale.v.z = Dot(Row(&matrix, 2), Row(&matrix, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Unit(Row(&matrix, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Unit(Row(&matrix, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Unit(Row(&matrix, 2));
    }
    if (scaled) {
        SetScale(self, &scale);
    } else if (self->def->kind == 0x6B11F90E) {
        SetScale(self, &_10AVec3Const$ONE);
    }
    SetObjectMatrix(self, &matrix);
}

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    char pad_40[0xC];
    ApeObj *object;                 /* 0x4C */
    char pad_50[8];
    struct GiantClankPlayer **state; /* 0x58 */
    char pad_5C[0x18];
    unsigned short moreFlags;       /* 0x74 */
} Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x3B4];
    Moby *held;                     /* 0x3B4 */
    char pad_3B8[0x1B8];
    char effects[0x658];            /* 0x570 */
    char states[0x5C];              /* 0xBC8 */
    float rocketTime[2];            /* 0xC24 */
    char pad_C2C[4];
    VEC3 bonePos;                   /* 0xC30 */
} GiantClankPlayer;

typedef struct McpGlobals {
    char pad_000[0x2F8];
    signed char form;               /* 0x2F8 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;           /* 0x00 */
} McpGlobalsRef;

typedef struct APEGDE_BoneComponent {
    char pad_00[0x14];
    VEC3 pos;                       /* 0x14 */
} APEGDE_BoneComponent;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                     /* 0x00 */
    VEC3 axisY;                     /* 0x0C */
    VEC3 axisZ;                     /* 0x18 */
    VEC3 center;                    /* 0x24 */
    float opening;                  /* 0x30 */
    float minDistance;              /* 0x34 */
    float maxDistance;              /* 0x38 */
    float minTurn;                  /* 0x3C */
    float maxTurn;                  /* 0x40 */
    float distanceStep;             /* 0x44 */
    float openingStep;              /* 0x48 */
    float turnStep;                 /* 0x4C */
} GENPAR_ConeVolume;

typedef struct GENPAR_QwarkRocketConfig {
    char data[0x54];
} GENPAR_QwarkRocketConfig;

/* What every batch of particles of one emitter has in common. */
typedef struct RocketSource {
    const GENPAR_QwarkRocketConfig *config; /* 0x00 */
    const GENPAR_ConeVolume *cone;  /* 0x04 */
    const VEC3 *velocity;           /* 0x08 */
    const MATRIX4 *matrix;          /* 0x0C */
} RocketSource;

extern McpGlobalsRef g_pMcpGlobals;
extern int G_levelId;
extern const VEC3 G_ZeroVector;
extern const VEC3 D_L05_00238600;
extern const VEC3 D_L05_00238610;
extern const GENPAR_QwarkRocketConfig D_L05_002032E0;
extern const GENPAR_QwarkRocketConfig D_L05_00203338;
extern int D_L05_0020338C;
extern float sqrtf(float x);
extern float floorf(float x);
extern APEGDE_BoneComponent *ANIM_GetBoneComponents__FPC4MobyUi(const Moby *moby, unsigned int bone);
extern void SetPos__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, VEC3 *pos);
extern void Sync__6ApeObjbT1(ApeObj *self, int a, int b);
extern void PostAnimCallback__12StateMachineP4Moby(void *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int scaled, int unit);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void MOBY_GetBoneLocalPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *out, unsigned int bone);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void GCP_CollideFist__FP16GiantClankPlayer(GiantClankPlayer *self);

extern void GENPAR_QwarkRocketEmit__FiPC24GENPAR_QwarkRocketConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(
    int system, const GENPAR_QwarkRocketConfig *config, const GENPAR_ConeVolume *cone,
    const VEC3 *velocity, const MATRIX4 *matrix, int count, float start, float step);

static __inline__ void PlaceMoby(Moby *moby)
{
    if (moby->object != 0) {
        PlaceObject(moby->object, &moby->mat);
    }
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void ScaleRow(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetScaled(VEC3 *out, const VEC4 *v, float s)
{
    SetVec3(out, s * v->x, s * v->y, s * v->z);
}

static __inline__ void Normalized(VEC3 *out, const VEC4 *v)
{
    float s = 1.0f / Length(v);

    SetScaled(out, v, s);
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void SetCone(GENPAR_ConeVolume *cone, float opening, float minDistance, float maxDistance,
    float minTurn, float maxTurn)
{
    cone->opening = opening;
    cone->minDistance = minDistance;
    cone->maxDistance = maxDistance;
    cone->minTurn = minTurn;
    cone->maxTurn = maxTurn;
    cone->distanceStep = (cone->maxDistance - cone->minDistance) * (1.0f / 2147483648.0f);
    cone->openingStep = cone->opening * (1.0f / 2147483648.0f);
    cone->turnStep = (cone->maxTurn - cone->minTurn) * (1.0f / 2147483648.0f);
}

/* Emits the particles due this frame and keeps the part of one left over. */
static __inline__ void EmitRocket(int system, const RocketSource *source, float *time, float rate)
{
    float start = *time;
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        GENPAR_QwarkRocketEmit__FiPC24GENPAR_QwarkRocketConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(
            system, source->config, source->cone, source->velocity, source->matrix, (int)count,
            (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

static __inline__ VEC4 *Mat4Row(MATRIX4 *m, int i)
{
    return &m->row[i];
}

/* The position of the bone of a nozzle counts twice. */
static __inline__ void DoublePosition(MATRIX4 *m)
{
    ScaleRow(Mat4Row(m, 3), 2.0f);
}

void GCP_AnimPostAnimCallback__FP4Moby(Moby *moby)
{
    APEGDE_BoneComponent *root = ANIM_GetBoneComponents__FPC4MobyUi(moby, 0);
    GiantClankPlayer *clank;

    if (root != 0) {
        root->pos.x *= 0.5f;
        root->pos.y *= 0.5f;
        root->pos.z *= 0.5f;
        SetPos__20APEGDE_BoneComponentR4VEC3(root, &root->pos);
        Sync__6ApeObjbT1(moby->object, 0, 0);
    }
    clank = *moby->state;
    PostAnimCallback__12StateMachineP4Moby(clank->states, moby);
    if (clank->held != 0) {
        if (G_levelId == 0x1B) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &clank->held->mat, 0x30, 1, 1);
            MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &clank->held->mat, 0.5f, 0.5f, 0.5f);
        } else {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &clank->held->mat, 0x30, 1, 0);
            MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &clank->held->mat, 0.5f, 0.5f, 0.5f);
        }
        PlaceMoby(clank->held);
    }
    GCP_CollideFist__FP16GiantClankPlayer(clank);
    MOBY_GetBoneLocalPos__FPC4MobyP4VEC3Ui(moby, &clank->bonePos, 0x2E);
    {
        GENPAR_ConeVolume cone;
        MATRIX4 m;
        RocketSource source;

        if (g_pMcpGlobals.instance->form == 0x17) {
            if (!(moby->moreFlags & 2)) {
                VEC3 offset;

                MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &m, 4);
                DoublePosition(&m);
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&cone.center, &m, &D_L05_00238610);
                Normalized(&cone.axisZ, &m.row[0]);
                Negate(&cone.axisZ);
                Normalized(&cone.axisX, &m.row[2]);
                Normalized(&cone.axisY, &m.row[1]);
                source.config = &D_L05_002032E0;
                source.velocity = &G_ZeroVector;
                source.matrix = &moby->mat;
                source.cone = &cone;
                SetCone(&cone, 3.14159265f / 3.0f, 0.0f, 0.0f, -3.14159265f, 3.14159265f);
                EmitRocket(D_L05_0020338C, &source, &clank->rocketTime[0], 200.0f * (1.0f / 50.0f));
                {
                    VEC3 r = { 0.0f, 0.0f, 0.0f };

                    r.x = D_L05_00238610.x;
                    r.y = -D_L05_00238610.y;
                    r.z = D_L05_00238610.z;
                    offset = r;
                }
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&cone.center, &m, &offset);
                EmitRocket(D_L05_0020338C, &source, &clank->rocketTime[1], 200.0f * (1.0f / 50.0f));
            }
        } else {
            MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &m, 0x3F);
            DoublePosition(&m);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&cone.center, &m, &D_L05_00238600);
            Normalized(&cone.axisZ, &m.row[2]);
            Negate(&cone.axisZ);
            Normalized(&cone.axisX, &m.row[0]);
            Normalized(&cone.axisY, &m.row[1]);
            if (G_levelId == 0x1B) {
                source.config = &D_L05_00203338;
            } else {
                source.config = &D_L05_002032E0;
            }
            source.velocity = &G_ZeroVector;
            source.matrix = &moby->mat;
            source.cone = &cone;
            SetCone(&cone, 3.14159265f / 3.0f, 0.0f, 0.0f, -3.14159265f, 3.14159265f);
            EmitRocket(D_L05_0020338C, &source, &clank->rocketTime[0], 200.0f * (1.0f / 50.0f));
            MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &m, 0x44);
            DoublePosition(&m);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&cone.center, &m, &D_L05_00238600);
            EmitRocket(D_L05_0020338C, &source, &clank->rocketTime[1], 200.0f * (1.0f / 50.0f));
        }
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(clank->effects, moby);
}
