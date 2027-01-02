/* DamHydro_UpdateController__FP4Moby -- 1836 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs an electric arc of the dam while its group is near: places its model, starts the arc and its sound
 * between the generator and the obstacle, then draws it and hurts what it touches. Away from it all stops.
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

/* The same from a matrix of four full rows. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* As PlaceOnPacked, from a matrix of full rows; one class of nodes also gets its scale back to one. */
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
    char pad5C[8];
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

typedef struct Electric_Data Electric_Data;
typedef struct Electric_Config Electric_Config;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct MobyForm { char pad00[0x20]; unsigned model; char pad24[0x10]; } MobyForm;
typedef struct MobyFuncs { char pad00[0x28]; void (*updateRenderPos)(Moby *moby); } MobyFuncs;
struct MobyClass { char pad00[4]; MobyForm *forms; char pad08[8]; MobyFuncs *funcs; };

typedef struct DamHydroParams {
    Moby *obstacle;                 /* 0x00 */
    float highTime;                 /* 0x04 */
    float lowTime;                  /* 0x08 */
} DamHydroParams;

typedef struct DamHydroContent {
    Electric_Data *electric;        /* 0x00 */
    VEC3f start;                    /* 0x04 */
    VEC3f end;                      /* 0x10 */
    char pad1C[8];
    unsigned sound;                 /* 0x24 */
} DamHydroContent;

extern const Electric_Config D_L26_00203840;
extern const SOUND_ASSET_HANDLE D_L26_00336A48;
extern const VEC3f G_UpVector;
extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern int SOUND_IsHandleValid__FUi(unsigned handle);
extern void SOUND_StopPositionalSound__FUib(unsigned handle, int stop);

extern unsigned SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound,
    const VEC3f *pos, float volume, float pitch, int loop, float a, float b, float c);

extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);

extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(Electric_Data *data,
    const Electric_Config *config, const VEC3f *start, const VEC3f *end, const VEC3f *up);

extern VEC3f *VehicleObstacle_GetRenderPos__FP4Moby(Moby *moby);
extern void DamHydro_DrawElectricity__FP4Moby(Moby *self);
extern void DamHydro_DamageStuff__FP4Moby(Moby *self);

static __inline__ void CopyVec(VEC3f *out, const VEC3f *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int IsFinite(float v)
{
    return (*(int *)&v & 0x7F800000) != 0x7F800000;
}

void DamHydro_UpdateController__FP4Moby(Moby *self)
{
    DamHydroParams *params = self->params;
    DamHydroContent *content = self->content;

    if (VehicleSection_IsGroupCollidable__Fi(self->group)) {
        PlaceObjKindOnRows(self->obj, self->mtx);
        self->flags |= 0x2000000;
        SetVisible__6ApeObjbT1(self->obj, 1, 0);
        self->flags &= ~0x20;
    }
    if (!VehicleSection_IsGroupCollidable__Fi(self->group)) {
        if (self->phase) {
            if (SOUND_IsHandleValid__FUi(content->sound))
                SOUND_StopPositionalSound__FUib(content->sound, 1);
            Electric_Stop__FP13Electric_Data(content->electric);
            self->phase = 0;
        }
        self->timer = 0.0f;
        return;
    }
    self->timer -= 1.0f / 25.0f;
    if (self->phase == 0) {
        CopyVec(&content->start, (VEC3f *)&self->mtx[3]);
        CopyVec(&content->end, (VEC3f *)&params->obstacle->mtx[3]);
        if (params->obstacle->cls->forms[params->obstacle->form].model == 0x80D24A9D) {
            content->start.y += 0.2f;
            content->end.y += 0.2f;
            self->phase = 2;
            self->timer = params->lowTime;
        } else {
            content->start.y += 1.9f;
            content->end.y += 1.9f;
            self->phase = 1;
            self->timer = params->highTime;
        }
        Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(content->electric, &D_L26_00203840, &content->start, &content->end, &G_UpVector);
        content->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L26_00336A48, &content->start, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    } else {
        VEC3f pos;

        CopyVec(&pos, VehicleObstacle_GetRenderPos__FP4Moby(params->obstacle));
        if (!IsFinite(pos.x) || !IsFinite(pos.y) || !IsFinite(pos.z)) {
            params->obstacle->cls->funcs->updateRenderPos(params->obstacle);
            CopyVec(&pos, VehicleObstacle_GetRenderPos__FP4Moby(params->obstacle));
        }
        DamHydro_DrawElectricity__FP4Moby(self);
        DamHydro_DamageStuff__FP4Moby(self);
    }
}
