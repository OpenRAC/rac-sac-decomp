/* func_L01_1B8368 -- 1028 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finishes a loaded tie class: points its ties back to it, resolves its mesh,
 * creates a geometry instance with the matrix and scale of every tie that is not
 * ignored, and loads the collision mesh of the class. The second argument is not used.
 * The rows of the matrix and the scale are copied as whole quadwords, with a fourth
 * component that nothing sets, as in the retail code.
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

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

/* A vector of the engine: four floats in one quadword. */
typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } v;
} AVec3;

typedef struct AMtx { AVec3 row[4]; } AMtx;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                  /* 0x60 */
} ApeGeomDef;

typedef struct ObjectColor {
    unsigned char c[4];
} ObjectColor;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                           /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                        /* 0x90 */
    unsigned long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long scaled : 1;
    unsigned long unk_A0_35 : 6;
    unsigned long opacity : 8;
    unsigned long unk_A0_49 : 15;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    unsigned int hiddenParts;           /* 0x118 */
    char pad_11C[0x14];
    ObjectColor color;                  /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ void SetVec(AVec3 *a, const VEC4 *b)
{
    float x = b->x;
    float y = b->y;
    float z = b->z;

    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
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

static __inline__ void SetMatrix(ApeObj *object, const AMtx *m)
{
    CopyMtx(&object->mtx, m);
    Dirty__6ApeObj(object);
}

static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

typedef struct CollisionMesh CollisionMesh;
typedef struct WadFileHeader WadFileHeader;
typedef struct ApeWorld ApeWorld;
struct TieClass;

/* One placed tie, followed by eight bytes for each of its parts. */
typedef struct Tie {
    MATRIX4 matrix;                     /* 0x00 */
    struct TieClass *owner;             /* 0x40 */
    char pad_44[4];
    ApeObj *instance;                   /* 0x48 */
    char pad_4C[0x16];
    unsigned char partCount;            /* 0x62 */
    char pad_63;
} Tie;

typedef struct TieClass {
    unsigned int nameSignature;         /* 0x00 */
    unsigned int mesh;                  /* 0x04: signature, then handle */
    CollisionMesh *collision;           /* 0x08: signature, then mesh */
    unsigned int sound;                 /* 0x0C: signature, then handle */
    Tie *ties;                          /* 0x10 */
    unsigned int tieCount;              /* 0x14 */
} TieClass;

typedef struct ApeLevelInst {
    ApeWorld *world;                    /* 0x00 */
} ApeLevelInst;

typedef struct McpGlobals {
    char pad_00[0x1C09C];
    ApeLevelInst *level;                /* 0x1C09C */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;
typedef struct CountRef { unsigned short value; } CountRef;
extern McpGlobalsRef g_pMcpGlobals;
extern CountRef s_TieIgnoreCount;
extern unsigned short s_TieStartIndex[];
extern unsigned int func_L01_1B8E58(unsigned int signature, int type, unsigned int nameSignature);
extern int func_L01_1B71F0(int signature, int type);
extern ApeGeomDef *GDEMESH_GetMesh__Fi(int handle);
extern int LOADER_inTieIgnoreList__FUsUsPUs(unsigned short tieClass, unsigned short index, unsigned short *starts);
extern ApeObj *Create__18ApeGeomInstanceMgrP10ApeGeomDef(ApeGeomDef *def);
extern void RegisterResource__8ApeWorldP10ApeBaseObj(ApeWorld *self, void *object);
extern AMtx *Normalize__4AMtx(AMtx *self);
extern WadFileHeader *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);
extern CollisionMesh *LOADER_LoadColMesh__FP15WAD_FILE_HEADER(WadFileHeader *header);
extern void COLDRAW_Init__FP13CollisionMesh(CollisionMesh *mesh);

static __inline__ float Length(const AVec3 *v)
{
    return EeSqrt(Dot(v, v));
}

static __inline__ void CalcScale(AMtx *m, AVec3 *scale)
{
    float x = Length(Row(m, 0));
    float y = Length(Row(m, 1));
    float z = Length(Row(m, 2));

    scale->v.x = x;
    scale->v.y = y;
    scale->v.z = z;
}

static __inline__ Tie *NextTie(Tie *tie)
{
    return (Tie *)((char *)tie + (tie->partCount * 8 + sizeof(Tie)));
}

/* Points every tie of the class back to it. */
static __inline__ void SetOwner(TieClass *self)
{
    Tie *tie = self->ties;
    unsigned int i;

    for (i = 0; i < self->tieCount; i++) {
        tie->instance = 0;
        tie->owner = self;
        tie = NextTie(tie);
    }
}

void func_L01_1B8368(TieClass *self, char *wad)
{
    short index = 0;

    SetOwner(self);
    self->mesh = func_L01_1B8E58(self->mesh, 1, self->nameSignature);
    if (self->mesh != 0xFFFFFFFF) {
        ApeGeomDef *def = GDEMESH_GetMesh__Fi(self->mesh);
        Tie *tie = self->ties;
        unsigned int i;

        for (i = 0; i < self->tieCount; i++) {
            if (!LOADER_inTieIgnoreList__FUsUsPUs(s_TieIgnoreCount.value, index, s_TieStartIndex)) {
                AMtx matrix;

                tie->instance = Create__18ApeGeomInstanceMgrP10ApeGeomDef(def);
                RegisterResource__8ApeWorldP10ApeBaseObj(g_pMcpGlobals.instance->level->world, tie->instance);
                ToAMtx(&matrix, &tie->matrix);
                {
                    AVec3 scale;

                    CalcScale(&matrix, &scale);
                    Normalize__4AMtx(&matrix);
                    SetMatrix(tie->instance, &matrix);
                    SetScale(tie->instance, &scale);
                }
            }
            index++;
            tie = NextTie(tie);
        }
    }
    s_TieIgnoreCount.value++;
    if (self->collision != 0) {
        self->collision = LOADER_LoadColMesh__FP15WAD_FILE_HEADER(
            LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE((unsigned int)self->collision, 6));
        if (self->collision != 0) {
            COLDRAW_Init__FP13CollisionMesh(self->collision);
        }
    }
    self->sound = func_L01_1B71F0(self->sound, 6);
}
