/* CrateShared_NotifyMoved__FP18CrateShared_TroupeP4Moby -- 2076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows a crate that has moved: refreshes its place in the troupe and in the dynamic grid,
 * then moves every crate that stands on it, one above the other, by the same distance. The retail
 * code also tests again that each of these crates exists before it places its render object.
 * The fourth components of the local matrix rows, and of the scale measured from them, are
 * never set; they are copied to the render object with the others.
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
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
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

static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void SetObjectMatrix(ApeObj *object, const MATRIX4 *matrix)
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
    } else if (object->def->hash == 0x6B11F90E) {
        SetScale(object, &_10AVec3Const$ONE);
    }
    SetMatrix(object, &m);
}

typedef struct CrateShared_Troupe CrateShared_Troupe;
struct Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00, 0xFFFF when it is in no grid */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    struct Moby *owner;             /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* One crate of a troupe. */
typedef struct CrateMember {
    char pad_00[3];
    unsigned char slot;             /* 0x03 */
    VEC3 center;                    /* 0x04 */
} CrateMember;

typedef struct CrateForm {
    VEC3 center;                    /* 0x00 */
    char pad_0C[0x14];
} CrateForm;

typedef struct CrateSlot {
    unsigned char state;            /* 0x00 */
    char pad_01[7];
} CrateSlot;

typedef struct CrateGroup {
    char pad_00[8];
    CrateForm *forms;               /* 0x08 */
    CrateSlot *slots;               /* 0x0C */
} CrateGroup;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[4];
    unsigned char form;             /* 0x44 */
    char pad_45[7];
    CrateMember *member;            /* 0x4C */
    CrateGroup *group;              /* 0x50 */
    char pad_54[4];
    WorldGridIntersectResult *entry; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    struct Moby *above;             /* 0x68 */
    char pad_6C[0xC];
    unsigned char fallFlags;        /* 0x78 */
    char pad_79[3];
    ApeObj *object;                 /* 0x7C */
} Moby;

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_CrateCollScale;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

extern void GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(VEC3 *out, const VEC3 *scale, const VEC3 *right, const VEC3 *up,
    const VEC3 *forward);

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *entry, const VEC3 *min, const VEC3 *max, int attributes);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

/* Half size of the axis-aligned box around a crate with the given axes. */
static __inline__ void GetExtent(VEC3 *out, const VEC3 *right, const VEC3 *up, const VEC3 *forward)
{
    GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(out, &G_CrateCollScale, right, up, forward);
}

/* Axis-aligned box around a crate. */
static __inline__ void GetBox(const Moby *moby, VEC3 *min, VEC3 *max)
{
    VEC3 half;
    VEC3 centre;

    GetExtent(&half, (const VEC3 *)&moby->matrix.row[0], (const VEC3 *)&moby->matrix.row[1],
        (const VEC3 *)&moby->matrix.row[2]);
    AddScaled(&centre, (const VEC3 *)&moby->matrix.row[3], (const VEC3 *)&moby->matrix.row[1], -0.5f);
    Sub(min, &centre, &half);
    Add(max, &centre, &half);
}

/* Takes an entry out of the grid that holds it. */
static __inline__ void RemoveEntry(WorldGrid *grid, WorldGridIntersectResult *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

/* Puts an entry into the first grid, out of the one that holds it. */
static __inline__ void MoveEntry(WorldGridIntersectResult *entry, const VEC3 *min, const VEC3 *max, int attributes)
{
    RemoveEntry(&G_dynaGrid[entry->grid], entry);
    entry->grid = 0;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[0], entry, min, max, attributes);
}

/* Refreshes the crate's centre and marks its slot of the troupe as changed. */
static __inline__ void RefreshMember(CrateMember *member, Moby *moby)
{
    CrateGroup *group = moby->group;
    CrateSlot *slot = group->slots;

    slot += member->slot;
    slot->state = 2;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&member->center, &moby->matrix, &group->forms[moby->form].center);
}

static __inline__ void RefreshCollision(Moby *moby)
{
    VEC3 min;
    VEC3 max;

    GetBox(moby, &min, &max);
    MoveEntry(moby->entry, &min, &max, 0x181);
}

static __inline__ void PlaceObject(Moby *moby)
{
    if (moby != 0)
        SetObjectMatrix(moby->object, &moby->matrix);
}

/* Whether a crate is there, does not move and takes part in collisions. */
static __inline__ int CanCarry(const Moby *moby)
{
    return (((moby->flags & 0x2F) ^ 1) | (moby->fallFlags & 0x18)) == 0;
}

void CrateShared_NotifyMoved__FP18CrateShared_TroupeP4Moby(CrateShared_Troupe *self, Moby *moby)
{
    CrateMember *member = moby->member;
    VEC3 last;

    if (member == 0)
        return;
    last = member->center;
    RefreshMember(member, moby);
    RefreshCollision(moby);
    {
        VEC3 move;
        Moby *below;
        Moby *above;

        Sub(&move, &member->center, &last);
        below = moby;
        while ((above = below->above) != 0) {
            if (!CanCarry(above)) {
                below->above = 0;
                break;
            }
            AddTo((VEC3 *)&above->matrix.row[3], &move);
            if (above->member != 0) {
                RefreshMember(above->member, above);
                RefreshCollision(above);
            }
            PlaceObject(above);
            below = above;
        }
    }
}
