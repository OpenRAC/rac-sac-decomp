/* VehicleSection_Draw__FP4MobyPC4VEC3 -- 1768 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a section of the track at the given position: moves its scenery, shrubs and mobys along
 * with it from their saved places and shows them.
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

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ VEC3 *GetPos(Moby *moby)
{
    return (VEC3 *)moby->mtx.m[3];
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* A fixed piece of scenery. */
typedef struct Tie {
    MATRIX43 mtx;                   /* 0x00 */
    char pad_40[8];
    ApeObj *object;                 /* 0x48 */
} Tie;

static __inline__ void Tie_UpdateObject(Tie *tie)
{
    ApeObj *object = tie->object;

    if (object != 0)
        Object_SetScaledMatrix(object, &tie->mtx);
}

typedef struct Shrub {
    MATRIX43 mtx;                   /* 0x00 */
} Shrub;

typedef struct SectionParams {
    char *trigger;                  /* 0x00 */
    char pad_04[8];
    unsigned char group;            /* 0x0C */
} SectionParams;

typedef struct SectionGroup {
    Tie **ties;                     /* 0x00 */
    int tieCount;                   /* 0x04 */
    Shrub **shrubs;                 /* 0x08 */
    int shrubCount;                 /* 0x0C */
    Moby **mobys;                   /* 0x10 */
    int mobyCount;                  /* 0x14 */
} SectionGroup;

extern SectionGroup D_L08_003225F0[];
extern void TIE_DisableCollision__FP3Tie(Tie *tie);
extern void LEVEL_RestoreBackupTieMatrix__FP3Tie(Tie *tie);
extern void SHRUB_DisableCollision__FP5Shrub(Shrub *shrub);
extern void LEVEL_RestoreBackupShrubMatrix__FP5Shrub(Shrub *shrub);
extern void LEVEL_RestoreBackupMobyMatrix__FP4Moby(Moby *moby);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

void VehicleSection_Draw__FP4MobyPC4VEC3(Moby *self, const VEC3 *position)
{
    SectionParams *params;
    SectionGroup *group;
    VEC3 move;

    self->mode = 1;
    self->flags &= ~0x20;
    params = self->params;
    SubVec3(&move, position, (VEC3 *)(params->trigger + 0x34));
    group = &D_L08_003225F0[params->group];
    {
        Tie **end = group->ties + group->tieCount;
        Tie **it;

        for (it = group->ties; it != end; it++) {
            Tie *tie = *it;

            TIE_DisableCollision__FP3Tie(tie);
            LEVEL_RestoreBackupTieMatrix__FP3Tie(tie);
            AddTo((VEC3 *)tie->mtx.m[3], &move);
            if (tie->object != 0)
                SetVisible__6ApeObjbT1(tie->object, 1, 0);
            Tie_UpdateObject(tie);
        }
    }
    {
        Shrub **end = group->shrubs + group->shrubCount;
        Shrub **it;

        for (it = group->shrubs; it != end; it++) {
            Shrub *shrub = *it;

            SHRUB_DisableCollision__FP5Shrub(shrub);
            LEVEL_RestoreBackupShrubMatrix__FP5Shrub(shrub);
            AddTo((VEC3 *)shrub->mtx.m[3], &move);
        }
    }
    {
        Moby **end = group->mobys + group->mobyCount;
        Moby **it;

        for (it = group->mobys; it != end; it++) {
            Moby *moby = *it;

            if ((moby->flags & 7) == 1) {
                LEVEL_RestoreBackupMobyMatrix__FP4Moby(moby);
                AddTo(GetPos(moby), &move);
                MOBY_Moved__FP4Moby(moby);
            }
        }
    }
    CopyVec3(GetPos(self), position);
}
