/* Lvl07CraneCrate_Update__FP4Mobyf -- 2244 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets a crate of the crane fall: it waits until the crane is in state 2, then falls faster and faster with its
 * twin until it is on the ground, where the twin is removed, dust rises and the camera shakes. A crate whose
 * crane is gone is put on the ground at once. The fourth components of the measured scale and of the matrix rows
 * copied to the scene node of the twin are never set.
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

/* An aligned matrix from the four rows of a moby; the fourth components stay unset. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Places a node by a matrix whose axes may carry a scale, which goes to the scale of the node. Without one, a node of
 * one class gets its scale set back to one. */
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

typedef VEC3f VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int shrapnel;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct MobyClass {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->cls->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->cls->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void ReinsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                         const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    InsertTransient(link, min, max, attributes, grid);
}

/* Enters a link again after its owner moved; an owner without a collision box leaves the grid. */
static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        ReinsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

typedef struct LinkedParams {
    char pad_00[0x25];
    unsigned char active;           /* 0x25 */
} LinkedParams;

typedef struct Lvl07CraneCrateParams {
    float drop;                     /* 0x00 */
    Moby *twin;                     /* 0x04 */
    Moby *crane;                    /* 0x08 */
    Moby *linked;                   /* 0x0C */
} Lvl07CraneCrateParams;

typedef struct Lvl07CraneCrateContent {
    WorldGridTransientLink link;    /* 0x00 */
    float speed;                    /* 0x18 */
    float startHeight;              /* 0x1C */
} Lvl07CraneCrateContent;

typedef struct DustParams DustParams;

typedef struct DUST_ConeEmitter {
    VEC3 side;                      /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 look;                      /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    float cosAngle;                 /* 0x30 */
    float inner;                    /* 0x34 */
    float outer;                    /* 0x38 */
    const DustParams *params;       /* 0x3C */
    VEC3 velocity;                  /* 0x40 */
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

typedef struct SoundHandle { int id[2]; } SoundHandle;
extern float D_L19_002786A8;
extern int D_L19_002786AC;
extern const DustParams D_L19_002BB5C8;
extern const SoundHandle D_L19_003BEFC8;
extern Moby *g_pActivePlayer;
extern float cosf(float x);
extern float floorf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *self, int a, int b, int c);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *velocity);

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol,
                                                                          float pitch, int b, float dist,
                                                                          unsigned char c, int d);

extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int bank, const DUST_ConeEmitter *emitter, int count, float first,
                                                     float step);

static __inline__ void CopyVec(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NegateVec(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void ScaleVec(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

/* Emits a number of particles, spread over the frame. */
static __inline__ void EmitAtRate(int bank, const DUST_ConeEmitter *emitter, float *carry, float rate, float least)
{
    float step = 1.0f / rate;
    float start = *carry;
    float total = start + rate;
    float count = floorf(total);

    if (count > least) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(bank, emitter, (int)count, (1.0f - start) * step, step);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

/* The crate is on the ground: the twin goes away, dust rises and the camera shakes. */
static __inline__ void Land(Moby *self, Lvl07CraneCrateParams *params, Lvl07CraneCrateContent *content)
{
    DUST_ConeEmitter dust;
    VEC3 impulse;

    self->mtx[3].y = content->startHeight - params->drop;
    params->twin->mtx[3].y -= content->startHeight - params->drop;
    MOBY_DestroyMoby__FP4MobybN21(params->twin, 1, 1, 1);
    if (params->linked != 0)
        ((LinkedParams *)params->linked->params)->active = 0;
    CopyVec(&dust.pos, &self->mtx[3]);
    dust.pos.y -= D_L19_002786A8;
    dust.cosAngle = cosf(1.308997f);
    dust.inner = 0.0f;
    dust.outer = 0.0f;
    dust.params = &D_L19_002BB5C8;
    dust.velocity.x = 0.0f;
    dust.velocity.y = 0.0f;
    dust.velocity.z = 0.0f;
    dust.parent = 0;
    CopyVec(&dust.side, &self->mtx[0]);
    NegateVec(&dust.up, &self->mtx[2]);
    CopyVec(&dust.look, &self->mtx[1]);
    {
        float carry = 0.0f;

        EmitAtRate(D_L19_002786AC, &dust, &carry, 50.0f, 0.0f);
    }
    ScaleVec(&impulse, &g_pActivePlayer->mtx[2], 30.0f);
    CAMSHAKE_VelocityImpulse__FPC4VEC3(&impulse);
}

void Lvl07CraneCrate_Update__FP4Mobyf(Moby *self, float dt)
{
    Lvl07CraneCrateParams *params = self->params;
    Lvl07CraneCrateContent *content = self->content;

    if (self->state == 0) {
        if (!(params->crane->flags & 1)) {
            self->mtx[3].y = content->startHeight - params->drop;
            params->twin->flags |= 0x200000;
            MOBY_DestroyMoby__FP4MobybN21(params->twin, 1, 1, 1);
            if (params->linked != 0)
                ((LinkedParams *)params->linked->params)->active = 0;
            self->flags |= 0x10;
        } else if (params->crane->state == 2) {
            self->state = 1;
        }
    } else if (self->state == 1) {
        content->speed += 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (content->speed > 1.0f)
            content->speed = 1.0f;
        self->mtx[3].y -= content->speed;
        params->twin->mtx[3].y -= content->speed;
        if (self->mtx[3].y < content->startHeight - params->drop) {
            Land(self, params, content);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BEFC8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->flags |= 0x10;
        }
        PlaceObjKindOnRows(params->twin->obj, params->twin->mtx);
        UpdateTransient(&content->link, GetFormAttributes(self, ((unsigned int)self->flags >> 3) & 1));
    }
}
