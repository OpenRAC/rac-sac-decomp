/* FlyingCarSpawner_Update__FP4Mobyf -- 3128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts new flying cars on the lanes of a spawner, all but the last, one frame in three. A lane whose end is in view
 * near the camera gets cars when its start is not, or when it is the first lane; so does an empty lane whose two ends
 * have both just come into view there. Such a lane is filled up to the number of cars its length calls for: the new
 * cars are placed at even steps from its start, each of a random form and swaying from random angles. Once the guard
 * of the level has been activated, all cars are hidden instead.
 *
 * As in the retail code, the random number asked for before the lanes is not used, the vector from the start to the
 * end of a lane is stored and never read, the object of a new car is tested for null twice, the second time after it
 * was already used, and the fourth components of the matrix rows and of the scale copied to the model of a car are
 * never set. When a scale is reset to one, the retail code still compares it with one to set the scale flag.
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

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef struct AMtxQ { u128 r[4]; } AMtxQ;
typedef struct VEC3f { float x, y, z; } VEC3f;
typedef struct VEC4 { float x, y, z, w; } VEC4;

/* The one-byte bool of C++, which comes back in a register of its own size. */
typedef struct Bool { unsigned char value; } Bool;

typedef struct RGBA8 { unsigned char r, g, b, a; } RGBA8;

/* A node of the scene graph. */
typedef struct ApeObj {
    char pad00[0x10];
    AMtx ltm;                         /* 0x10 */
    char pad50[0x40];
    AVec3 scale;                      /* 0x90 */
    unsigned long long flagsLow : 34; /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long flagsMid : 6;
    unsigned long long opacity : 8;
    unsigned long long flagsHigh : 15;
    char padA8[0x24];
    struct ApeClass *cls;             /* 0xCC */
    char padD0[0x48];
    int texture;                      /* 0x118 */
    char pad11C[0x14];
    RGBA8 tint;                       /* 0x130 */
} ApeObj;

typedef struct ApeClass { char pad00[0x60]; unsigned id; } ApeClass;
extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = EeAbs(a - b) < epsilon;
    return near;
}

static __inline__ Bool SameVec(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool same;

    same.value = 0;
    if (IsNear(a->x, b->x, epsilon).value && IsNear(a->y, b->y, epsilon).value && IsNear(a->z, b->z, epsilon).value)
        same.value = 1;
    return same;
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void CopyMtx4(AMtx *dst, const AMtx *src)
{
    u128 a = ((const AMtxQ *)src)->r[0];
    u128 b = ((const AMtxQ *)src)->r[1];
    u128 c = ((const AMtxQ *)src)->r[2];
    u128 d = ((const AMtxQ *)src)->r[3];

    ((AMtxQ *)dst)->r[0] = a;
    ((AMtxQ *)dst)->r[1] = b;
    ((AMtxQ *)dst)->r[2] = c;
    ((AMtxQ *)dst)->r[3] = d;
}

static __inline__ void SetScale(ApeObj *obj, const AVec3 *s)
{
    *(u128 *)&obj->scale = *(const u128 *)s;
    obj->scaled = !SameVec(&obj->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(obj);
}

static __inline__ void SetLtm(ApeObj *obj, const AMtx *m)
{
    CopyMtx4(&obj->ltm, m);
    Dirty__6ApeObj(obj);
}

static __inline__ void SetXyz(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void PutPos(AVec3 *d, const VEC4 *s)
{
    SetXyz(d, s->x, s->y, s->z);
}

/* An aligned matrix from the x, y and z of four full rows. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Gives a node the matrix of four full rows, its scale kept apart from its axes. When the rows are not scaled,
   one class of nodes gets its scale back to one. */
static __inline__ void PlaceKindOnRows(ApeObj *obj, const VEC4 *row)
{
    AVec3 scale;
    AMtx m;
    AMtx t;
    int scaled;

    MtxFromRows(&t, row);
    CopyMtx4(&m, &t);
    scaled = 0;
    scale.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.x = EeSqrt(scale.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.y = EeSqrt(scale.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.z = EeSqrt(scale.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        SetScale(obj, &scale);
    else if (obj->cls->id == 0x6B11F90E)
        SetScale(obj, &_10AVec3Const$ONE);
    SetLtm(obj, &m);
}

static __inline__ void PlaceObjKindOnRows(ApeObj *obj, const VEC4 *row)
{
    if (obj)
        PlaceKindOnRows(obj, row);
}

typedef struct Moby Moby;
typedef struct MobyClass MobyClass;

/* A game object; its first four rows are its matrix. */
struct Moby {
    VEC4 mtx[4];                    /* 0x00 */
    MobyClass *cls;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad47;
    void *owner;                    /* 0x48 */
    ApeObj *obj;                    /* 0x4C */
    struct MobyType *type;          /* 0x50 */
    void *params;                   /* 0x54 */
    void *content;                  /* 0x58 */
    unsigned uid;                   /* 0x5C */
    char pad60[4];
    int flags;                      /* 0x64 */
    unsigned color;                 /* 0x68 */
    unsigned tint;                  /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short texture;         /* 0x74 */
    char pad76;
    unsigned char updateDist;       /* 0x77 */
    char pad78[3];
    unsigned char group;            /* 0x7B */
};

typedef struct Cubic3D {
    float coef[12];
} Cubic3D;

typedef struct SwayParams {
    float step;                     /* 0x00 */
    float width;                    /* 0x04 */
} SwayParams;

typedef struct SpawnerParams {
    char pad_00[0xC];
    float density;                  /* 0x0C */
    float speed;                    /* 0x10 */
    char pad_14[0x8];
    SwayParams side;                /* 0x1C */
    SwayParams up;                  /* 0x24 */
    SwayParams forward;             /* 0x2C */
} SpawnerParams;

typedef struct SpawnerState {
    int frame;                      /* 0x00 */
    unsigned int delay;             /* 0x04 */
    int forms[16];                  /* 0x08 */
    int formCount;                  /* 0x48 */
    int laneCount;                  /* 0x4C */
    int carCount;                   /* 0x50 */
    Cubic3D *lanes;                 /* 0x54 */
    unsigned char *laneFlags;       /* 0x58 */
    signed char *laneCars;          /* 0x5C */
    unsigned char enabled;          /* 0x60 */
} SpawnerState;

/* A point turning around the origin by a fixed angle a frame. */
typedef struct Sway {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
} Sway;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    ApeObj *obj;                    /* 0x10 */
} LWMODEL_File;

typedef struct FlyingCar_Actor {
    struct FlyingCar_Actor *next;   /* 0x00 */
    Moby *spawner;                  /* 0x04 */
    float time;                     /* 0x08 */
    float rate;                     /* 0x0C */
    unsigned char lane;             /* 0x10 */
    unsigned char alpha;            /* 0x11 */
    unsigned char mode;             /* 0x12 */
    char pad_13[0x1];
    Sway side;                      /* 0x14 */
    Sway up;                        /* 0x24 */
    Sway forward;                   /* 0x34 */
    char pad_44[0x40];
    LWMODEL_File model;             /* 0x84 */
} FlyingCar_Actor;

typedef struct FlyingCar_ActorList {
    FlyingCar_Actor *first;         /* 0x00 */
} FlyingCar_ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[0x8];
    FlyingCar_ActorList *actors;    /* 0x0C */
} ACTOR_Block;

typedef struct FlyingCar_Troupe {
    char pad_00[0x8];
    ACTOR_Block *blocks;            /* 0x08 */
    char pad_0C[0x10];
    const void *geometry;           /* 0x1C */
    char pad_20[4];
} FlyingCar_Troupe;

typedef struct TroupeArray {
    FlyingCar_Troupe *troupes;      /* 0x00 */
} TroupeArray;

typedef struct McpGlobals {
    char pad_00[0x1C09C];
    void **world;                   /* 0x1C09C */
} McpGlobals;

typedef struct TroupeCount {
    unsigned int value;             /* 0x00 */
} TroupeCount;

extern TroupeArray D_L07_0025B408;
extern TroupeCount D_L07_0025B40C;
extern McpGlobals *g_pMcpGlobals;
extern const VEC4 g_identityMatrix[4];
extern unsigned char Lvl03Guard_HasActivated__Fv(void);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void FlyingCarSpawner_Tweaker_Update__FP4Moby(Moby *self);
extern void FlyingCarSpawner_Debug_Update__FP4Moby(Moby *self);
extern void MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(VEC3f *out, const Cubic3D *cubic, float t);
extern FlyingCar_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, FlyingCar_Troupe *troupe, int count);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const void *geometry);
extern void RegisterResource__8ApeWorldP10ApeBaseObj(void *world, ApeObj *obj);

static __inline__ float Random01(void)
{
    return rand() * 4.656613e-10f;
}

/* An angle between minus pi and pi, from a random number. */
static __inline__ float ToAngle(float random)
{
    return random * 4.656612318e-10f * 2.0f * 3.1415927f - 3.1415927f;
}

static __inline__ void LimitTo(signed char *value, int max)
{
    if (*value > max)
        *value = max;
}

static __inline__ int RandomInt(const int *limit)
{
    int count = *limit;

    return count ? rand() % count : 0;
}

/* A lane without cars whose two ends have both just come into view near the camera. */
static __inline__ int NeedsFill(const SpawnerState *state, unsigned int lane)
{
    int fill = 0;

    if ((state->laneFlags[lane + 1] & 8) && (state->laneFlags[lane] & 8) && state->laneCars[lane] == 0)
        fill = 1;
    return fill;
}

/* A lane whose end is in view near the camera while its start is not, or the first lane when its end is in view. */
static __inline__ int IsStart(const SpawnerState *state, unsigned int lane)
{
    int start = 0;

    if ((state->laneFlags[lane + 1] & 0x18) && ((state->laneFlags[lane] & 7) || lane == 0))
        start = 1;
    return start;
}

static __inline__ void Subtract(VEC3f *out, const VEC3f *a, const VEC3f *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3f *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* The cosine and the sine of an angle between minus pi and pi. */
static __inline__ void CosSin(float *c, float *s, float angle)
{
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    *s = sine;
    *c = cosine;
}

static __inline__ void StartSway(Sway *sway, float angle, float step, float width)
{
    float c;
    float s;

    CosSin(&c, &s, angle);
    CosSin(&sway->stepCos, &sway->stepSin, step);
    sway->x = c * width;
    sway->y = s * width;
}

/* Hides the cars of all spawners. */
static __inline__ void HideCars(void)
{
    unsigned int i;
    ACTOR_Block *block;
    FlyingCar_Actor *car;
    FlyingCar_Actor *next;

    for (i = 0; i < D_L07_0025B40C.value; i++) {
        FlyingCar_Troupe *troupe = &D_L07_0025B408.troupes[i];

        for (block = troupe->blocks; block != 0; block = block->next) {
            for (car = block->actors->first; car != 0; car = next) {
                next = car->next;
                if (car->model.obj != 0)
                    SetVisible__6ApeObjbT1(car->model.obj, 0, 0);
            }
        }
    }
}

void FlyingCarSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    SpawnerState *state = self->content;
    SpawnerParams *params = self->params;
    float spacing;
    unsigned int lane;

    state->frame++;
    state->delay++;
    if (!state->enabled)
        return;
    if (Lvl03Guard_HasActivated__Fv()) {
        HideCars();
        return;
    }
    FlyingCarSpawner_Tweaker_Update__FP4Moby(self);
    FlyingCarSpawner_Debug_Update__FP4Moby(self);
    if (state->delay < 3)
        return;
    state->delay = 0;
    rand();
    spacing = 1.0f / params->density;
    for (lane = 0; lane < state->laneCount - 1; lane++) {
        int fill = NeedsFill(state, lane);
        int start = IsStart(state, lane);
        int mode = 0;

        if (fill)
            mode = 1;

        if (start || fill) {
            VEC3f from;
            VEC3f to;
            VEC3f path;
            float length;
            float rate;
            float need;
            float time;
            float speed;
            int count;
            int i;

            MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(&from, &state->lanes[lane], 0.0f);
            MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(&to, &state->lanes[lane], 1.0f);
            Subtract(&path, &to, &from);
            length = Length(&path);
            rate = 1.0f / length;
            need = length * params->density - state->laneCars[lane];
            count = (int)need;
            if (need < 1.0f && Random01() < need)
                count = 1;
            time = 0.0f;
            speed = params->speed;
            for (i = 0; i < count; i++) {
                float carTime = time * rate;
                float side = rand();
                float up = rand();
                float forward = rand();
                int emitted = 1;
                FlyingCar_Troupe *troupe;
                FlyingCar_Actor *car;

                side = ToAngle(side);
                up = ToAngle(up);
                forward = ToAngle(forward);
                troupe = &D_L07_0025B408.troupes[state->forms[RandomInt(&state->formCount)]];
                car = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, troupe, 1);
                if (car == 0)
                    break;
                car->time = carTime;
                car->lane = lane;
                car->rate = speed * rate;
                car->spawner = self;
                car->alpha = 0;
                car->mode = mode;
                StartSway(&car->side, side, params->side.step, params->side.width);
                StartSway(&car->up, up, params->up.step, params->up.width);
                StartSway(&car->forward, forward, params->forward.step, params->forward.width);
                LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&car->model, troupe->geometry);
                if (car->model.obj != 0) {
                    RegisterResource__8ApeWorldP10ApeBaseObj(*g_pMcpGlobals->world, car->model.obj);
                    SetVisible__6ApeObjbT1(car->model.obj, 1, 0);
                    car->model.obj->opacity = car->alpha;
                    PlaceObjKindOnRows(car->model.obj, g_identityMatrix);
                }
                state->laneCars[lane]++;
                LimitTo(&state->laneCars[lane], 126);
                time += spacing;
            }
        }
    }
}
