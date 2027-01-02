/* LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC4VEC3N42f -- 1484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws one piece of shrapnel from the given position with the given velocity and axes: starts
 * its body with a random spin, and gives it an object of its form when the form has a mesh.
 */

/* Vector, matrix and object types, and the placement of an object by a world matrix. */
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
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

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
    unsigned long moreFlags : 29;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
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

static __inline__ void SetFrom3(AVec3 *out, const VEC3 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix43(AMtx *out, const MATRIX43 *in)
{
    SetFrom3(Row(out, 0), &in->row[0]);
    SetFrom3(Row(out, 1), &in->row[1]);
    SetFrom3(Row(out, 2), &in->row[2]);
    SetFrom3(Row(out, 3), &in->row[3]);
}

/* The same for a matrix without the fourth column. */
static __inline__ void PlaceObject43(ApeObj *self, const MATRIX43 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix43(&copy, world);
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
    }
    SetObjectMatrix(self, &matrix);
}

typedef struct BodyConfig {
    int unk_00;
} BodyConfig;

typedef struct LWSHRAPNEL_Config {
    char pad_00[0x14];
    float spinMin;                  /* 0x14 */
    float spinMax;                  /* 0x18 */
    char pad_1C[0xC];
    BodyConfig body;                /* 0x28 */
} LWSHRAPNEL_Config;

typedef struct GeomVtEntry {
    short delta;
    short index;
    ApeObj *(*fn)(void *self, int flags);
} GeomVtEntry;

typedef struct GeomVtable {
    GeomVtEntry entries[11];
} GeomVtable;

typedef struct Geom {
    char pad_00[0xC];
    GeomVtable *vtable;             /* 0x0C */
} Geom;

typedef struct LWSHRAPNEL_Form {
    char pad_00[0x10];
    Geom *geom;                     /* 0x10 */
    char pad_14[8];
    VEC3 offset;                    /* 0x1C */
    char pad_28[0xC];
} LWSHRAPNEL_Form;

typedef struct LWSHRAPNEL_Troupe {
    char pad_00[0x1C];
    const LWSHRAPNEL_Config *config; /* 0x1C */
    LWSHRAPNEL_Form *forms;         /* 0x20 */
} LWSHRAPNEL_Troupe;

typedef struct LWSHRAPNEL_Actor {
    MATRIX43 mtx;                   /* 0x00 */
    char body[0x38];                /* 0x30 */
    float age;                      /* 0x68 */
    float scale;                    /* 0x6C */
    float unk_70;                   /* 0x70 */
    float unk_74;                   /* 0x74 */
    int unk_78;                     /* 0x78 */
    unsigned int form;              /* 0x7C */
    ApeObj *object;                 /* 0x80 */
} LWSHRAPNEL_Actor;

typedef struct BALLPHYSICS_Dispatcher BALLPHYSICS_Dispatcher;
extern BALLPHYSICS_Dispatcher g_lwshrapnel;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern LWSHRAPNEL_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, LWSHRAPNEL_Troupe *troupe, int wanted);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(void *body, BALLPHYSICS_Dispatcher *dispatcher, const BodyConfig *config, const VEC3 *velocity, const VEC3 *axis, float sine, float cosine);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recursive);

/* Maps a rand() value kept as a float to a point between two bounds. */
static __inline__ float RandomBetween(float low, float high, float seed)
{
    return low + (high - low) * (seed * (1.0f / 2147483648.0f));
}

/* Starts the body of the actor with a velocity and a random spin. */
static __inline__ void StartBody(LWSHRAPNEL_Actor *actor, const LWSHRAPNEL_Config *config, const VEC3 *velocity)
{
    VEC3 axis;
    float low = config->spinMin;
    float high = config->spinMax;
    float a = (float)rand();
    float b = (float)rand();
    float c = (float)rand();
    float angle;
    float cosine;
    float sine;

    MU_RandSeedDirectionVec3__FP4VEC3ff(&axis, a, b);
    angle = RandomBetween(low, high, c);
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(actor->body, &g_lwshrapnel, &config->body, velocity, &axis, sine, cosine);
}

static __inline__ ApeObj *CreateInstance(Geom *geom)
{
    return geom->vtable->entries[10].fn((char *)geom + geom->vtable->entries[10].delta, 5);
}

static __inline__ void InitActor(LWSHRAPNEL_Actor *actor, unsigned int form, float scale)
{
    actor->form = form;
    actor->unk_70 = 150.0f;
    actor->unk_74 = 1e30f;
    actor->age = 0.0f;
    actor->scale = scale;
    actor->object = 0;
}

void LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC4VEC3N42f(LWSHRAPNEL_Troupe *self, int form, const VEC3 *position, const VEC3 *velocity, const VEC3 *right, const VEC3 *up, const VEC3 *forward, float scale)
{
    int count;
    LWSHRAPNEL_Actor *actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, self, 1);

    if (count != 0) {
        const LWSHRAPNEL_Config *config = self->config;
        Geom *geom;

        InitActor(actor, (unsigned char)form, scale);
        actor->mtx.row[0] = *right;
        actor->mtx.row[1] = *up;
        actor->mtx.row[2] = *forward;
        actor->mtx.row[3] = *position;
        StartBody(actor, config, velocity);
        geom = self->forms[form].geom;
        if (geom != 0) {
            actor->object = CreateInstance(geom);
            SetVisible__6ApeObjbT1(actor->object, 1, 0);
            if (actor->object != 0) {
                PlaceObject43(actor->object, &actor->mtx);
            }
        }
    }
}
