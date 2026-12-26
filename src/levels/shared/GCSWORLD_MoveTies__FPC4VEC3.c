/* GCSWORLD_MoveTies__FPC4VEC3 -- 2336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the scenery of a space sector when the world slides under the ship. When the loop part
 * changes, the pieces of the new sector are first placed from their world positions. Pieces in
 * view are shown, faded with the distance, and the near ones that shine are listed as lights.
 * The fourth components of the local matrix rows, and of the scale measured from them, are never set
 * and are copied to the render object with the rest.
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
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;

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
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ void SetVec(AVec3 *a, const VEC3 *b)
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

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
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

static __inline__ void ToAMtx(AMtx *out, const MATRIX43 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void SetObjectMatrix(ApeObj *object, const MATRIX43 *matrix)
{
    AVec3 scale;
    AMtx m;
    int scaled;

    if (object == 0)
        return;
    ToAMtx(&m, matrix);
    scaled = 0;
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
    if (scaled) {
        SetScale(object, &scale);
    }
    SetMatrix(object, &m);
}

typedef struct TieSource {
    char pad_00[0x48];
    ApeObj *object;                 /* 0x48 */
} TieSource;
typedef struct LightNode {
    float unknown[1];
} LightNode;
typedef struct Tie {
    MATRIX43 mtx;                   /* 0x00 */
    unsigned short flags;           /* 0x30 */
    char pad_32[2];
    VEC3 center;                    /* 0x34 */
    float radius;                   /* 0x40 */
    unsigned int color;             /* 0x44 */
    char pad_48[0x14];
    LightNode light;                /* 0x5C */
    VEC3 worldPos;                  /* 0x60 */
    TieSource *source;              /* 0x6C */
} Tie;                              /* 0x70 */
typedef struct Sector {
    char pad_00[8];
    Tie **ties;                     /* 0x08 */
    int tieCount;                   /* 0x0C */
    char pad_10[4];
} Sector;                           /* 0x14 */
typedef struct LightEntry {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
    int type;                       /* 0x10 */
    void *item;                     /* 0x14 */
} LightEntry;                       /* 0x18 */
typedef struct LightCell {
    LightEntry *entries;            /* 0x00 */
    int count;                      /* 0x04 */
} LightCell;
typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;
typedef struct GcsWorld {
    char pad_000[0x3C];
    VEC3 origin;                    /* 0x03C */
    char pad_048[0x30];
    MATRIX3 camera;                 /* 0x078 */
    char pad_09C[0xD4];
    LightCell *cells;               /* 0x170 */
    LightEntry *farLights;          /* 0x174 */
    int farLightCount;              /* 0x178 */
    char pad_17C[0x1C];
    Sector *sectors;                /* 0x198 */
    char pad_19C[4];
    unsigned char *sectorOfPart;    /* 0x1A0 */
    Sector *sector;                 /* 0x1A4 */
} GcsWorld;
extern GcsWorld g_gcs_world;
extern int D_L24_0035EE88;
extern float g_tweak_gcsworld_fadeInDist;
extern float g_tweak_gcsworld_fog_farDist;
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ int Max(int a, int b)
{
    return a < b ? b : a;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float DotVec3(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SetLight(LightEntry *entry, const VEC3 *pos, float radius, int type, void *item)
{
    entry->pos = *pos;
    entry->radius = radius;
    entry->type = type;
    entry->item = item;
}

static __inline__ void AddCellLight(void *item, int type, const VEC3 *pos, float radius)
{
    const MATRIX3 *camera = &g_gcs_world.camera;
    int column, row, outside;
    LightCell *cell;

    row = (int)((DotVec3(pos, &camera->row[1]) - -48.0f) * (1.0f / 12.0f));
    column = (int)((DotVec3(pos, &camera->row[0]) - -96.0f) * (1.0f / 12.0f));
    outside = (column < 0 || column >= 16) | (row < 0) | (row >= 8);

    if (outside)
        return;
    cell = &g_gcs_world.cells[row * 16 + column];
    if (cell->count < 64) {
        SetLight(&cell->entries[cell->count], pos, radius, type, item);
        cell->count++;
    }
}

static __inline__ void AddFarLight(void *item, int type, const VEC3 *pos, float radius)
{
    if (g_gcs_world.farLightCount < 256) {
        SetLight(&g_gcs_world.farLights[g_gcs_world.farLightCount], pos, radius, type, item);
        g_gcs_world.farLightCount++;
    }
}

static __inline__ void ChangeSector(Sector *next)
{
    Sector *last = g_gcs_world.sector;
    const VEC3 *origin;

    if (next == last)
        return;
    origin = &g_gcs_world.origin;
    if (last != 0) {
        Tie **it = last->ties;
        Tie **end = it + last->tieCount;

        for (; it != end; it++)
            (*it)->flags |= 0x200;
    }
    {
        Tie **it = next->ties;
        Tie **end = it + next->tieCount;

        for (; it != end; it++) {
            Tie *tie = *it;

            if (!(tie->flags & 0x200))
                SubVec3(&tie->mtx.row[3], &tie->worldPos, origin);
        }
    }
    if (last != 0) {
        Tie **it = last->ties;
        Tie **end = it + last->tieCount;

        for (; it != end; it++)
            (*it)->flags &= ~0x200;
    }
    g_gcs_world.sector = next;
}

static __inline__ unsigned int SetAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

/* Lists the light of a piece where it stands now: in the cells around the ship or with the far ones. */
#define ADD_TIE_LIGHT(tie, flags)                                             \
    do {                                                                      \
        VEC3 lightPos;                                                        \
                                                                              \
        AddVec3(&lightPos, &(tie)->mtx.row[3], &(tie)->center);               \
        if ((flags) & 0x100)                                                  \
            AddCellLight(&(tie)->light, 2, &lightPos, (tie)->radius);         \
        else                                                                  \
            AddFarLight(&(tie)->light, 2, &lightPos, (tie)->radius);          \
    } while (0)

void GCSWORLD_MoveTies__FPC4VEC3(const VEC3 *offset)
{
    Sector *sector = &g_gcs_world.sectors[g_gcs_world.sectorOfPart[Max(0, D_L24_0035EE88)]];
    Tie **it;
    Tie **end;
    float fadeScale;
    float fadeInDist;
    float forwardX, forwardY, forwardZ;
    float moveX, moveY, moveZ;

    ChangeSector(sector);
    fadeInDist = g_tweak_gcsworld_fadeInDist;
    fadeScale = 1.0f / (fadeInDist - g_tweak_gcsworld_fog_farDist);
    forwardX = g_gcs_world.camera.row[2].x;
    forwardY = g_gcs_world.camera.row[2].y;
    forwardZ = g_gcs_world.camera.row[2].z;
    moveX = offset->x;
    moveY = offset->y;
    moveZ = offset->z;
    it = sector->ties;
    end = it + sector->tieCount;

    for (; it != end; it++) {
        Tie *tie = *it;
        float x = moveX + tie->mtx.row[3].x;
        float y = moveY + tie->mtx.row[3].y;
        float z = moveZ + tie->mtx.row[3].z;
        float lengthSq = x * x + y * y + z * z;
        float radius = tie->radius;
        float depth;
        float distance;
        int flags;

        tie->mtx.row[3].x = x;
        tie->mtx.row[3].y = y;
        tie->mtx.row[3].z = z;
        depth = (x + tie->center.x) * forwardX + (y + tie->center.y) * forwardY + (z + tie->center.z) * forwardZ + radius;
        distance = Sqrt(lengthSq) - radius;
        flags = tie->flags & ~1;
        if (distance < fadeInDist && depth > 0.0f) {
            unsigned int color = tie->color;

            if (distance > g_tweak_gcsworld_fog_farDist)
                color = SetAlpha(color, (int)((fadeInDist - distance) * fadeScale * 255.9f));
            else
                color |= 0xFF000000;
            tie->color = color;
            tie->source->object->opacity = color >> 24;
            flags |= 1;
            SetObjectMatrix(tie->source->object, &tie->mtx);
            SetVisible__6ApeObjbT1(tie->source->object, 1, 0);
        } else {
            SetVisible__6ApeObjbT1(tie->source->object, 0, 0);
        }
        tie->flags = flags;
        if (distance < 300.0f && (flags & 0x81) == 0x81) {
            ADD_TIE_LIGHT(tie, flags);
        }
    }
}
