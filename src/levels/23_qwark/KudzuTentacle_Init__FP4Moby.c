/* KudzuTentacle_Init__FP4Moby -- 1956 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a kudzu tentacle: its length, its animation from a random frame and at a random speed, its
 * wave of enemies, and the place of its model. The tentacles of three given objects are moved a
 * little sideways and forward first. As in the retail code, the object is tested for null twice, and the
 * fourth components of its matrix rows and of its scale are never set but are copied to it with the others.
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

/* An aligned matrix from the x, y and z of four full rows; the w of its own rows stays unset. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. Without a scale, one class
   of nodes gets its scale set back to one. */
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

typedef struct MobyLink { Moby *moby; } MobyLink;
typedef struct TriggerLink { int unk_00[3]; } TriggerLink;
typedef struct Range { float min, max; } Range;

typedef struct KudzuTentacleParams {
    TriggerLink trigger;            /* 0x00 */
    MobyLink wave;                  /* 0x0C */
    MobyLink eye;                   /* 0x10 */
} KudzuTentacleParams;

typedef struct KudzuTentacleContent {
    float length;                   /* 0x00 */
    float invLength;                /* 0x04 */
    unsigned char hit;              /* 0x08 */
} KudzuTentacleContent;

typedef struct WaveContent {
    char pad00[0x68];
    unsigned char count;            /* 0x68 */
} WaveContent;

typedef struct MobyAnim {
    char pad00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

extern const Range D_L23_00243B20;

/* A setting kept in a structure of its own. */
typedef struct Tunable { float value; } Tunable;

extern Tunable D_L23_0020C588;
extern Tunable D_L23_0020C58C;
extern Tunable D_L23_0020C590;
extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *self, unsigned int anim);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern float sqrtf(float x);
extern int rand(void);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float RandomIn(const Range *range)
{
    float min = range->min;
    float width = range->max - min;

    return min + width * (rand() * 4.656613e-10f);
}

/* Queues the enemy in its wave, when it has one that is not full. */
static __inline__ void AddToWave(MobyLink *link, Moby *self)
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((WaveContent *)link->moby->content)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, self, 0);
    }
}

static __inline__ void MoveAlong(VEC4 *pos, const VEC4 *axis, float distance)
{
    pos->x += axis->x * distance;
    pos->y += axis->y * distance;
    pos->z += axis->z * distance;
}

static __inline__ void SetSize(ApeObj *obj, float size)
{
    AVec3 scale;

    SetXyz(&scale, size, size, size);
    SetScale(obj, &scale);
}

int KudzuTentacle_Init__FP4Moby(Moby *self)
{
    KudzuTentacleParams *params = self->params;
    KudzuTentacleContent *content = self->content;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->eye, 0);
    content->length = Length(&self->mtx[2]);
    content->hit = 0;
    content->invLength = 1.0f / content->length;
    self->flags |= 0x800000;
    MOBY_SnapMobyAnimRandStart__FP4MobyUi(self, 0);
    ((MobyAnim *)self->owner)->speed = RandomIn(&D_L23_00243B20);
    AddToWave(&params->wave, self);
    self->flags |= 0x2000000;
    if (self->obj != 0) {
        if (self->uid == 0x23495673 || self->uid == 0xBA4007C9 || self->uid == 0xCD47375F) {
            MoveAlong(&self->mtx[3], &self->mtx[0], D_L23_0020C58C.value);
            MoveAlong(&self->mtx[3], &self->mtx[2], D_L23_0020C590.value);
        }
        PlaceObjKindOnRows(self->obj, self->mtx);
        SetSize(self->obj, D_L23_0020C588.value);
        SetVisible__6ApeObjbT1(self->obj, 1, 0);
    }
    return 1;
}
