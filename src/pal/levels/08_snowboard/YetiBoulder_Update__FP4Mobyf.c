/* YetiBoulder_Update__FP4Mobyf -- 4088 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a boulder thrown by a yeti. When its flight time is over, it predicts where Clank's vehicle
 * will be 50 frames later and goes over that place. From then on it follows the predicted place, spins
 * and grows to two and a half times its size; in the last 16 frames it comes down, and it bursts at the
 * end.
 *
 * As in the retail code, the fourth components of the matrix rows and of the scale copied to the model
 * are never set, the speed of the spring is stored and then overwritten with 0 when the point is
 * reached, and the new matrix is scaled by one.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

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

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* Four rows of three floats, each padded to 16 bytes. */
typedef struct MATRIX43 {
    float m[4][4];
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags;            /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long *flags, int bit, unsigned long on)
{
    unsigned long old = *flags;

    *flags = (old & ~(1UL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix43(AMtx *m, const MATRIX43 *src)
{
    AVec3_FromRow(Row(m, 0), src->m[0]);
    AVec3_FromRow(Row(m, 1), src->m[1]);
    AVec3_FromRow(Row(m, 2), src->m[2]);
    AVec3_FromRow(Row(m, 3), src->m[3]);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* Gives the model the matrix, its scale kept apart from its axes. */
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix43(&tmp, src);
    CopyMatrix(&m, &tmp);
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        Object_SetScale(object, &scale);
    else if (object->def->typeId == 0x6B11F90E)
        Object_SetScale(object, &_10AVec3Const$ONE);
    Object_SetMatrix(object, &m);
}

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nextForm;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

struct Moby {
    MATRIX43 mtx;                   /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    void *anim;                     /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    float alpha;                    /* 0x68 */
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[3];
    unsigned char glow;             /* 0x79 */
    char pad_7A;
    unsigned char section;          /* 0x7B */
    ApeObj *ownObject;              /* 0x7C */
};

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Gives the model of a moby the matrix of the moby. */
static __inline__ void Moby_UpdateObject(Moby *moby)
{
    ApeObj *object = moby->object;

    if (object != 0)
        Object_SetScaledMatrix(object, &moby->mtx);
}

typedef struct Row4 {
    float x, y, z, w;
} Row4;

typedef struct MATRIX4 {
    Row4 right;                     /* 0x00 */
    Row4 up;                        /* 0x10 */
    Row4 forward;                   /* 0x20 */
    Row4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct BoulderState {
    VEC3 velocity;                  /* 0x00 */
    VEC3 ground;                    /* 0x0C */
    VEC3 lastPos;                   /* 0x18 */
    VEC3 normal;                    /* 0x24 */
    float spinSin;                  /* 0x30 */
    float spinCos;                  /* 0x34 */
    float speed;                    /* 0x38 */
} BoulderState;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
    float innerRadius;              /* 0x0C */
    float radius;                   /* 0x10 */
    float speed;                    /* 0x14 */
    float scale;                    /* 0x18 */
    const void *config;             /* 0x1C */
} DUST_SphereEmitter;

typedef struct DEBRIS_PlaneEmitter {
    VEC3 pos;                       /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    const MATRIX4 *plane;           /* 0x18 */
    float drag;                     /* 0x1C */
    float spinDrag;                 /* 0x20 */
    float floor;                    /* 0x24 */
    const void *config;             /* 0x28 */
} DEBRIS_PlaneEmitter;

typedef void (*DrawCallback)(Moby *moby);
extern const VEC3 G_AtVector;
extern const SOUND_ASSET_HANDLE G_YetiSoundHandle;
extern int D_L08_001F0820[];
extern int D_L08_001F081C[];
extern const char D_L08_00225D18[];
extern const char D_L08_00225D50[];
extern int rand(void);
extern float cosf(float x);
extern int YetiBoulder_PredictValidGroundPos__FP4VEC3fT0(VEC3 *pos, float frames, VEC3 *normal);
extern void YetiBoulder_Depenetrate__FP4MobyP4VEC3(Moby *self, VEC3 *pos);
extern void YetiBoulder_DrawCallback__FP4Moby(Moby *moby);
extern int VehicleSection_MakeValidPos__FP4VEC3ffT0(VEC3 *pos, float radius, float height, VEC3 *normal);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void LeftMulRotateAxisXInternal__FP4VEC3T0PC4VEC3T2ff(VEC3 *a, VEC3 *b, const VEC3 *c, const VEC3 *d, float s, float c2);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);
extern void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int system, const DEBRIS_PlaneEmitter *emitter, int count, float first, float step);
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float force, Moby *owner, unsigned int id, unsigned int damage, unsigned int flags, int type, int strength, unsigned int ignore);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern int MOBY_RegisterDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, DrawCallback callback, int stage);

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void SubtractXZ(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeFlat(VEC3 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->z * v->z;

    if (square < 9.536743e-07f) {
        CopyXZ(v, fallback);
    } else {
        float scale = 1.0f / Sqrt(square);

        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomUpTo(float range)
{
    return RandomUnit() * range;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = Sqrt(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

/* Turns the up and forward axes about the right axis. */
static __inline__ void Spin(MATRIX4 *m, float s, float c)
{
    LeftMulRotateAxisXInternal__FP4VEC3T0PC4VEC3T2ff((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->up, (VEC3 *)&m->forward, s, c);
}

static __inline__ float Lerp(float from, float to, float t)
{
    return from + t * (to - from);
}

/* Brings a point to its goal as a damped spring does. */
static __inline__ void SpringTo(VEC3 *point, float *speed, const VEC3 *goal, float step, float damping)
{
    float goalX = goal->x;
    float goalY = goal->y;
    float goalZ = goal->z;
    float x = point->x - goalX;
    float y = point->y - goalY;
    float z = point->z - goalZ;
    float distance = Sqrt(x * x + y * y + z * z);
    float next = (*speed + distance * step) * damping;
    float left = next + distance * damping;

    *speed = next - left * step;
    if (left <= 0.0f) {
        *speed = 0.0f;
        SetVec3(point, goalX, goalY, goalZ);
    } else {
        float scale = left / distance;

        SetVec3(point, goalX + x * scale, goalY + y * scale, goalZ + z * scale);
    }
}

/* Builds a matrix whose forward axis is a direction. */
static __inline__ void LookAlong(MATRIX4 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&m->right, (VEC3 *)&m->up, forward);
    CopyVec3((VEC3 *)&m->forward, forward);
}

void YetiBoulder_Update__FP4Mobyf(Moby *self, float dt)
{
    BoulderState *state = self->state;
    MATRIX4 *mtx = (MATRIX4 *)&self->mtx;

    switch (self->mode) {
    case 2:
        AddTo((VEC3 *)&mtx->pos, &state->velocity);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            if (YetiBoulder_PredictValidGroundPos__FP4VEC3fT0(&state->ground, 50.0f, &state->normal)) {
                float s;
                float c;

                self->timer = 50.0f;
                self->mode = 3;
                SubtractXZ((VEC3 *)&mtx->forward, &state->ground, (VEC3 *)&mtx->pos);
                NormalizeFlat((VEC3 *)&mtx->forward, &G_AtVector);
                mtx->forward.y = 0.0f;
                VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&mtx->right, (VEC3 *)&mtx->up, (VEC3 *)&mtx->forward);
                SinCos(RandomUpTo(6.2831855f) + -3.1415927f, &s, &c);
                Spin(mtx, s, c);
                MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, mtx, 1.0f, 1.0f, 1.0f);
                SinCos(RandomUpTo(3.1415927f * (1.0f / 25.0f)) + 3.1415927f * (1.0f / 25.0f), &s, &c);
                state->spinSin = s;
                state->spinCos = c;
                CopyXZ((VEC3 *)&mtx->pos, &state->ground);
                state->speed = 0.0f;
            }
        }
        Moby_UpdateObject(self);
        break;
    case 3: {
        VEC3 goal;
        float before;
        float after;
        float scale;

        Spin(mtx, state->spinSin, state->spinCos);
        before = Lerp(2.5f, 1.0f, self->timer / 50.0f);
        self->timer -= 1.0f;
        after = Lerp(2.5f, 1.0f, self->timer / 50.0f);
        scale = after / before;
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, mtx, scale, scale, scale);
        YetiBoulder_PredictValidGroundPos__FP4VEC3fT0(&goal, self->timer, 0);
        SpringTo(&state->ground, &state->speed, &goal, 1.0f / 50.0f, 0.98347145f);
        YetiBoulder_Depenetrate__FP4MobyP4VEC3(self, &state->ground);
        VehicleSection_MakeValidPos__FP4VEC3ffT0(&state->ground, 1.0f, 30.0f, &state->normal);
        CopyXZ((VEC3 *)&mtx->pos, &state->ground);
        if (self->timer <= 16.0f)
            mtx->pos.y = state->ground.y + 1.75f + self->timer / 16.0f * 10.0f;
        Moby_UpdateObject(self);
        if (self->timer <= 0.0f) {
            DUST_SphereEmitter dust;
            DEBRIS_PlaneEmitter debris;
            MATRIX4 plane;

            self->flags |= 0x20;
            ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(mtx, 0x7AD88246);
            CopyVec3(&dust.pos, &state->ground);
            dust.innerRadius = 0.0f;
            dust.speed = 0.0f;
            dust.scale = 1.0f;
            dust.config = D_L08_00225D18;
            dust.radius = 0.3f;
            EmitParticles__FiPC18DUST_SphereEmitteriff(D_L08_001F0820[0], &dust, 80, 0.0f, 0.0f);
            CopyVec3(&debris.pos, &state->ground);
            debris.config = D_L08_00225D50;
            debris.floor = state->ground.y + -1.0f;
            debris.drag = 0.0f;
            debris.spinDrag = 1.0f;
            LookAlong(&plane, &state->normal);
            debris.plane = &plane;
            debris.velocity.x = 0.0f;
            debris.velocity.y = 0.0f;
            debris.velocity.z = 0.0f;
            EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L08_001F081C[0], &debris, 100, 0.0f, 0.0f);
            GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&state->ground, 1.75f, 5.0f, 0, 0x29, 1, 0xAE3E, 0, 2, 0);
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&G_YetiSoundHandle, (VEC3 *)&mtx->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        MOBY_RegisterDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self, YetiBoulder_DrawCallback__FP4Moby, 2);
        break;
    }
    }
    CopyVec3(&state->lastPos, (VEC3 *)&mtx->pos);
}
