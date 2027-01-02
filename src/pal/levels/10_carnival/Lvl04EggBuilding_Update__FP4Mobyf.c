/* Lvl04EggBuilding_Update__FP4Mobyf -- 2748 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the egg building: it moves and turns to its place along a smooth curve, then lands with a
 * sound, a shake and dust, and its cover rises until it is open.
 * The fourth components of the local matrix rows, and of the scale measured from them, are never
 * set; they are copied to the object with the others.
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

/* Vector, matrix and object types, and the placement of an object by a world matrix. */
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

/* Splits the length of the axes from the matrix: the object keeps the two apart. */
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
    void *cls;                      /* 0x40 */
    char unk_44;
    unsigned char state;            /* 0x45 */
    unsigned char unk_46;           /* 0x46 */
    unsigned char unk_47;
    ApeObj *mesh;                   /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    int unk_50;
    void *config;                   /* 0x54 */
    void *vars;                     /* 0x58 */
    int unk_5C[2];
    int flags;                      /* 0x64 */
    unsigned int color;             /* 0x68 */
    unsigned int shownColor;        /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short lights;          /* 0x74 */
    unsigned short unk_76;
    unsigned char unk_78;           /* 0x78 */
    char unk_79[2];
    unsigned char section;          /* 0x7B */
    int unk_7C;
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    int words[2];
} SOUND_ASSET_HANDLE;

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recursive);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float range, unsigned char flags, int looped);

static __inline__ VEC3 *Position(Moby *moby)
{
    return (VEC3 *)&moby->mat.row[3];
}

static __inline__ VEC3 *Forward(Moby *moby)
{
    return (VEC3 *)&moby->mat.row[2];
}

static __inline__ VEC3 *Up(Moby *moby)
{
    return (VEC3 *)&moby->mat.row[1];
}

static __inline__ void SyncObject(Moby *moby)
{
    if (moby->object != 0) {
        PlaceObject(moby->object, &moby->mat);
    }
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

typedef struct ClassVtable {
    char pad_00[0x28];
    void (*update)(Moby *moby);     /* 0x28 */
} ClassVtable;

typedef struct MobyClass {
    char pad_00[0x10];
    const ClassVtable *vtable;      /* 0x10 */
} MobyClass;

typedef struct EggBuildingConfig {
    Moby *target;                   /* 0x00 */
    Moby *cover;                    /* 0x04 */
} EggBuildingConfig;

typedef struct EggBuildingVars {
    VEC3 startPos;                  /* 0x00 */
    VEC3 startUp;                   /* 0x0C */
    float progress;                 /* 0x18 */
    int unk_1C;
    float coverHeight;              /* 0x20 */
    unsigned char hasLanded;        /* 0x24 */
    unsigned char isOpen;           /* 0x25 */
} EggBuildingVars;

typedef struct DUST_WaveEmitter {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    float unk_18;                   /* 0x18 */
    float unk_1C;                   /* 0x1C */
    const void *colors;             /* 0x20 */
} DUST_WaveEmitter;

extern const SOUND_ASSET_HANDLE D_L10_003B2570;
extern const char D_L10_002AEE20[];
extern int D_L10_0026E510;
extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern void Lvl04EggBuilding_Moved__FP4Moby(Moby *moby);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float a, float b, float c, float d, float e, float f);
extern void DUST_EmitWaveInLine__FiUiPC16DUST_WaveEmitterPC4VEC3N23(int system, unsigned int count, const DUST_WaveEmitter *emitter, const VEC3 *from, const VEC3 *to, const VEC3 *up);

/* Third degree polynomial. */
static __inline__ float Cubic(float a, float b, float c, float d, float t)
{
    float t2 = t * t;

    return a * t2 * t + b * t2 + c * t + d;
}

/* Point between two others. The weight is 2t^2 - t^3, which starts slowly. The last two coefficients of the
   polynomial are zero, and the retail code still multiplies t by the first and adds both. */
static __inline__ void Blend(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    float s = Cubic(-1.0f, 2.0f, 0.0f, 0.0f, t);

    out->x = from->x + (to->x - from->x) * s;
    out->y = from->y + (to->y - from->y) * s;
    out->z = from->z + (to->z - from->z) * s;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-7f)) {
        float inv = 1.0f / sqrtf(len2);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void Lvl04EggBuilding_Update__FP4Mobyf(Moby *moby, float dt)
{
    EggBuildingVars *vars = moby->vars;
    EggBuildingConfig *config = moby->config;

    if (moby->state == 1) {
        vars->progress += 0.03f;
        if (vars->progress >= 1.0f) {
            vars->progress = 1.0f;
            moby->state = 2;
        }
        Blend(Up(moby), &vars->startUp, Up(config->target), vars->progress);
        Cross((VEC3 *)&moby->mat.row[0], Up(moby), Forward(moby));
        Cross(Forward(moby), (VEC3 *)&moby->mat.row[0], Up(moby));
        Normalize(Forward(moby));
        Cross((VEC3 *)&moby->mat.row[0], Up(moby), Forward(moby));
        moby->mat.row[0].w = 0.0f;
        Normalize((VEC3 *)&moby->mat.row[0]);
        Cross(Up(moby), Forward(moby), (VEC3 *)&moby->mat.row[0]);
        moby->mat.row[1].w = 0.0f;
        Blend(Position(moby), &vars->startPos, Position(config->target), vars->progress);
        Lvl04EggBuilding_Moved__FP4Moby(moby);
    }
    if (!vars->isOpen && vars->progress > 0.9f) {
        if (!vars->hasLanded) {
            DUST_WaveEmitter emitter;
            VEC3 from;
            VEC3 to;

            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L10_003B2570, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(Position(moby), 225.0f, 2500.0f, 0.0f, 75.0f, 75.0f, 0.35f);
            vars->hasLanded = 1;
            if (config->cover != 0 && config->cover->object != 0) {
                SetVisible__6ApeObjbT1(config->cover->object, 1, 0);
            }
            emitter.unk_00 = 0.95f;
            emitter.unk_04 = 0.95f;
            emitter.unk_08 = 0.0f;
            emitter.unk_0C = 0.0f;
            emitter.unk_10 = (1.0f / 25.0f) * (1.0f / 25.0f);
            emitter.unk_14 = 2.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            emitter.unk_18 = 0.05f;
            emitter.unk_1C = 0.1f;
            emitter.colors = D_L10_002AEE20;
            CopyVec3(&from, (VEC3 *)&moby->mat.row[3]);
            AddScaled(&to, (VEC3 *)&moby->mat.row[3], (VEC3 *)&moby->mat.row[1], 14.0f);
            from.y -= 3.0f;
            to.y -= 3.0f;
            DUST_EmitWaveInLine__FiUiPC16DUST_WaveEmitterPC4VEC3N23(D_L10_0026E510, 50, &emitter, &from, &to, &G_UpVector);
        }
        if (config->cover != 0 && config->cover->mat.row[3].y < vars->coverHeight) {
            config->cover->mat.row[3].y += 1.0f;
            if (config->cover->mat.row[3].y > vars->coverHeight) {
                config->cover->mat.row[3].y = vars->coverHeight;
                vars->isOpen = 1;
            }
            ((MobyClass *)config->cover->cls)->vtable->update(config->cover);
        }
    }
    if (vars->isOpen && moby->state == 2) {
        moby->flags |= 0x10;
    }
    if (config->cover != 0) {
        SyncObject(config->cover);
    }
}
