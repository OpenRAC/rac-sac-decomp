/* Lvl08Thorns_Update__FP4Mobyf -- 3868 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a thorn: its warning mark grows while dust rises, the thorn shoots out, waits, draws back,
 * and the mark shrinks away before both are removed. While the mark grows and while it shrinks, its new size is
 * first set to zero and overwritten before it is read, as in the retail code. The fourth components of the
 * measured scale and of the matrix rows copied to the models are never set.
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

/* Four rows of four floats. */
typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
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

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    unsigned long long old = *flags;

    *flags = (old & ~(1ULL << bit)) | on << bit;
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
static __inline__ void AMtx_FromMatrix4(AMtx *m, const MATRIX4 *src)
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
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX4 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix4(&tmp, src);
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
    MATRIX4 mtx;                    /* 0x00 */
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

typedef struct Placed {
    Row4 right;                     /* 0x00 */
    Row4 up;                        /* 0x10 */
    Row4 forward;                   /* 0x20 */
    Row4 pos;                       /* 0x30 */
} Placed;

typedef struct PESTICIDE_ConeUpEmitter {
    VEC3 pos;                       /* 0x00 */
    float cosine;                   /* 0x0C */
    float floor;                    /* 0x10 */
    const void *config;             /* 0x14 */
} PESTICIDE_ConeUpEmitter;

/* The size that Ease works out, an object of one float. */
typedef struct Eased {
    float value;                    /* 0x00 */
} Eased;

typedef struct ThornsState {
    Moby *mark;                     /* 0x00 */
    float scale;                    /* 0x04 */
    float growStep;                 /* 0x08 */
    float fullScale;                /* 0x0C */
    float emitTime;                 /* 0x10 */
} ThornsState;

/* Handle of a particle system. */
typedef struct ParticleSystem {
    int id;                         /* 0x00 */
} ParticleSystem;

/* particle system of the dust */
extern ParticleSystem D_L23_0020C74C;

/* settings of the dust */
extern const char D_L23_00243C08[];

extern int rand(void);
extern float floorf(float x);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(int system, const PESTICIDE_ConeUpEmitter *emitter, int count, float first, float step);
extern void Lvl08Thorn_CollideWithPlayer__FP4Moby(Moby *moby);

/* Eased interpolation between two values. */
static __inline__ float SmoothLerp(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    t2 = t * t;
    return (*to - *from) * (-2.0f * t2 * t + 3.0f * t2) + *from;
}

static __inline__ Bool8 IsClose(float a, float b, float tolerance)
{
    Bool8 close;

    close.value = __builtin_fabsf(a - b) <= tolerance;
    return close;
}

/* Advances the time of an eased change and gives its value; true at the end. */
static __inline__ unsigned char Ease(float *out, float from, float to, float *time, float step)
{
    *time += step;
    if (*time > 1.0f)
        *time = 1.0f;
    *out = SmoothLerp(&from, &to, *time);
    if (IsClose(*time, 1.0f, 1.0e-5f).value)
        return 1;
    return 0;
}

static __inline__ void ScaleRow(Row4 *row, float s)
{
    row->x *= s;
    row->y *= s;
    row->z *= s;
}

/* Resizes the mark. */
static __inline__ void ScaleMark(Placed *mark, float ratio)
{
    ScaleRow(&mark->right, ratio);
    ScaleRow(&mark->up, ratio);
    ScaleRow(&mark->forward, ratio);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

/* Emits the particles due this frame, when more than the least number, and keeps the rest. */
static __inline__ void EmitContinuous(int system, const PESTICIDE_ConeUpEmitter *emitter, float *start, float step, float least)
{
    float rate = 1.0f / step;
    float old = *start;
    float time = old + step;
    float count = floorf(time);

    if (count > least) {
        EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(system, emitter, (int)count, (1.0f - old) * rate, rate);
        *start = time - count;
    } else {
        *start = time;
    }
}

static __inline__ void UpdateObjectIfAny(Moby *moby)
{
    if (moby != 0)
        Moby_UpdateObject(moby);
}

void Lvl08Thorns_Update__FP4Mobyf(Moby *self, float dt)
{
    ThornsState *state = self->state;

    if (self->mode == 0) {
        Eased scale = { 0.0f };

        if (Ease(&scale.value, 0.11f, state->fullScale, &self->timer, state->growStep)) {
            self->mode = 1;
            self->timer = 0.0f;
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x611FBB6B, 0x19D05FCB, (VEC3 *)&((Placed *)self)->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        ScaleMark((Placed *)state->mark, scale.value / state->scale);
        state->scale = scale.value;
        {
            PESTICIDE_ConeUpEmitter emitter;

            CopyVec3(&emitter.pos, (VEC3 *)&((Placed *)state->mark)->pos);
            emitter.floor = emitter.pos.y;
            emitter.config = D_L23_00243C08;
            emitter.cosine = 0.98f;
            EmitContinuous(D_L23_0020C74C.id, &emitter, &state->emitTime, 1.0f, 0.0f);
        }
    } else if (self->mode == 1) {
        self->timer += 1.0f / 25.0f;
        AddScaled((VEC3 *)&((Placed *)self)->pos, (VEC3 *)&((Placed *)self)->pos, (VEC3 *)&((Placed *)self)->up, 25.0f * (1.0f / 25.0f));
        if (self->timer >= 0.1f) {
            self->timer = RandomUnit() * 0.75f + 0.25f;
            self->mode = 2;
        }
        Lvl08Thorn_CollideWithPlayer__FP4Moby(self);
    } else if (self->mode == 2) {
        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f) {
            self->timer = 0.0f;
            self->mode = 3;
            self->phase = 0;
        }
        Lvl08Thorn_CollideWithPlayer__FP4Moby(self);
    } else if (self->mode == 3) {
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            AddScaled((VEC3 *)&((Placed *)self)->pos, (VEC3 *)&((Placed *)self)->pos, (VEC3 *)&((Placed *)self)->up, -10.0f * (1.0f / 25.0f));
            if (self->timer >= 0.25f) {
                self->phase = 1;
                self->timer = 0.0f;
            }
            Lvl08Thorn_CollideWithPlayer__FP4Moby(self);
        } else {
            Eased scale = { 0.0f };

            if (Ease(&scale.value, state->fullScale, 0.11f, &self->timer, 4.0f * (1.0f / 25.0f)))
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            ScaleMark((Placed *)state->mark, scale.value / state->scale);
            state->scale = scale.value;
        }
    }
    UpdateObjectIfAny(state->mark);
    UpdateObjectIfAny(self);
}
