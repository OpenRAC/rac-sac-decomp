/* GCSWORLD_LoadTies__Fv -- 1684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the static scenery of a level: every piece of the level file gets an entry with its place,
 * its bounding sphere, its colour and the list of its lights, the pieces of one kind are sorted by
 * material and collected in a group, and pieces with the same lights share one list. The radius comes
 * from the collision mesh, or without one from the box of the drawn object, times the longest axis.
 * As in the retail code, the size of that box is also stored in two temporaries that are never read,
 * and the index of a new list of lights is set to the number of lists, which it already is.
 */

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

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef unsigned int vfreg __attribute__((mode(TI)));

typedef struct VfMem { vfreg v; } VfMem;
/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}
static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

class Vector : public AVec3 {
public:
    Vector() {}
    Vector(vfreg v) { EeVuStore(this, v); }
    Vector &operator=(const Vector &v)
    {
        EeVuStore(this, EeVuLoad(&v));
        return *this;
    }

    float Length() const { return EeSqrt(EeDot3(x, y, z, x, y, z)); }
};

static inline Vector operator-(const Vector &a, const Vector &b)
{
    return Vector(EeVuSub(EeVuLoad(&a), EeVuLoad(&b)));
}

extern "C" const Vector _10AVec3Const$ZERO;

struct ApeAABox {
    Vector lo;                              /* 0x00 */
    Vector hi;                              /* 0x10 */

    ApeAABox() { hi = lo = _10AVec3Const$ZERO; }

    Vector Size() const
    {
        Vector size;

        size = hi - lo;
        return size;
    }
};

struct VEC3 { float x, y, z; };
struct MATRIX3 { VEC3 row[3]; };
struct MATRIX43 { VEC3 row[3]; VEC3 pos; };
struct ApeObj;
struct ApeGeomDef;

struct NodeLight {
    unsigned int color : 24;                /* 0x00 */
    unsigned int type : 8;
    unsigned int node;                      /* 0x04 */
};

struct CollisionMesh {
    int size;                               /* 0x00 */
    char pad_04[0x34];
    VEC3 min;                               /* 0x38 */
    VEC3 max;                               /* 0x44 */
};

struct TieModel {
    char pad_00[8];
    CollisionMesh *collision;               /* 0x08 */
};

/* A piece in the level file, with its lights behind it. */
struct TieSource {
    float mtx[4][4];                        /* 0x00 */
    TieModel *model;                        /* 0x40 */
    char pad_44[4];
    ApeObj *object;                         /* 0x48 */
    char pad_4C[0x10];
    unsigned int color;                     /* 0x5C */
    char pad_60[1];
    unsigned char flags;                    /* 0x61 */
    unsigned char lightCount;               /* 0x62 */
    char pad_63[1];
    NodeLight lights[1];                    /* 0x64 */
};

struct TieType {
    char pad_00[4];
    unsigned int mesh;                               /* 0x04 */
    char pad_08[8];
    TieSource *ties;                        /* 0x10 */
    int count;                              /* 0x14 */
};                                  /* 0x18 */

struct LevelHeader {
    char pad_00[0x24];
    TieType *tieTypes;                      /* 0x24 */
    int tieTypeCount;                       /* 0x28 */
    char pad_2C[4];
    int tieCount;                           /* 0x30 */
};

struct UberBOG {
    LevelHeader *level;                     /* 0x0000 */
};

struct Tie {
    MATRIX43 mtx;                           /* 0x00 */
    unsigned short flags;                   /* 0x30 */
    unsigned short lightList;               /* 0x32 */
    VEC3 center;                            /* 0x34 */
    float radius;                           /* 0x40 */
    unsigned int color;                     /* 0x44 */
    char pad_48[0x10];
    CollisionMesh *collision;               /* 0x58 */
    const void *callbacks;                  /* 0x5C */
    VEC3 worldPos;                          /* 0x60 */
    TieSource *source;                      /* 0x6C */
};                                      /* 0x70 */

struct LWMODEL_File { char data[0x14]; };

/* The pieces of one kind. */
struct TieGroup {
    TieType *type;                          /* 0x00 */
    Tie *ties;                              /* 0x04 */
    int count;                              /* 0x08 */
    LWMODEL_File model;                     /* 0x0C */
};                                 /* 0x20 */

struct GcsWorld {
    char pad_0000[0xE4];
    Tie *ties;                              /* 0x00E4 */
    int tieCount;                           /* 0x00E8 */
    TieGroup *groups;                       /* 0x00EC */
    int groupCount;                         /* 0x00F0 */
    char pad_00F4[4];
    int maxCollisionSize;                   /* 0x00F8 */
    char pad_00FC[0xAC];
    unsigned int *lightLists[32];           /* 0x01A8 */
    unsigned int lightData[1024];           /* 0x0228 */
    int lightListCount;                     /* 0x1228 */
};

extern "C" {
extern UberBOG G_UberBOG;
extern GcsWorld g_gcs_world;
extern const VEC3 g_zeroVec3;
extern const char D_L24_0025C828[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int GDEMESH_GetMesh__Fi(int index);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, float (*m)[4]);
extern float sqrtf(float x);
extern ApeAABox *CalcBBox__C6ApeObjR8ApeAABox(const ApeObj *self, ApeAABox *box);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern unsigned int *GCSWORLD_CreateLightCallList__FPUiiPC9NodeLighti(unsigned int *list, int size, const NodeLight *lights, int count);
extern int GCSWORLD_CompareTieInstancesByMaterial__FPCvT0(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *self, const ApeGeomDef *mesh);
extern void GCSWORLD_RefreshTies__Fv(void);
}

static inline void *New(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

static inline int Max(int a, int b)
{
    return a < b ? b : a;
}

static inline const float &Max(const float &a, const float &b)
{
    return a > b ? a : b;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Length(const VEC3 &v)
{
    return Sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline float Length(const float *v)
{
    return Sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static inline void Set(VEC3 &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

static inline void Middle(VEC3 &out, const VEC3 &a, const VEC3 &b)
{
    Set(out, (a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f, (a.z + b.z) * 0.5f);
}

static inline void Subtract(VEC3 &out, const VEC3 &a, const VEC3 &b)
{
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
}

static inline void Copy(VEC3 &out, const VEC3 &v)
{
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
}

/* The bool of the game: a single byte. */
struct Bool {
    unsigned char value;
};

static inline Bool IsSmall(const Tie &tie)
{
    Bool small;

    small.value = tie.radius < 6.0f;
    return small;
}

static inline Bool LightsDiffer(const NodeLight &a, const NodeLight &b)
{
    Bool differ;

    differ.value = a.color != b.color || a.node != b.node;
    return differ;
}

static inline void AllocateTies(GcsWorld &world, int count)
{
    world.ties = (Tie *)New(count * sizeof(Tie));
}

static inline void AllocateGroups(GcsWorld &world, int count)
{
    world.groups = (TieGroup *)New(count * sizeof(TieGroup));
}

extern "C" void GCSWORLD_LoadTies__Fv(void)
{
    unsigned short firstLit[32];
    int listCount;
    TieType *type;
    TieType *end;
    unsigned int *lightData;
    TieGroup *group;
    Tie *tie;

    AllocateTies(g_gcs_world, G_UberBOG.level->tieCount);
    AllocateGroups(g_gcs_world, G_UberBOG.level->tieTypeCount);
    listCount = 0;
    lightData = g_gcs_world.lightData;
    type = G_UberBOG.level->tieTypes;
    end = type + G_UberBOG.level->tieTypeCount;
    tie = g_gcs_world.ties;
    group = g_gcs_world.groups;
    for (; type != end; type++) {
        ApeGeomDef *mesh;
        Tie *first;
        TieSource *source;
        int left;
        int count;

        if (type->mesh == 0xFFFFFFFF) {
            continue;
        }
        first = tie;
        mesh = (ApeGeomDef *)GDEMESH_GetMesh__Fi(type->mesh);
        source = type->ties;
        for (left = type->count; left > 0; left--) {
            VEC3 center;
            float radius;
            float scale;
            CollisionMesh *collision = source->model->collision;
            const NodeLight *lights;
            int lightCount;
            int i;

            VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&tie->mtx, source->mtx);
            Copy(tie->worldPos, tie->mtx.pos);
            tie->collision = collision;
            tie->flags = source->flags & 0xFFFE;
            tie->source = source;
            tie->color = source->color;
            if (collision != 0) {
                VEC3 half;

                tie->flags |= 0x80;
                Middle(center, collision->min, collision->max);
                Subtract(half, center, collision->min);
                radius = Length(half);
                g_gcs_world.maxCollisionSize = Max(collision->size, g_gcs_world.maxCollisionSize);
            } else {
                ApeAABox box;

                CalcBBox__C6ApeObjR8ApeAABox(source->object, &box);
                radius = box.Size().Length() * 0.5f;
                center = g_zeroVec3;
            }
            scale = Max(Length(&tie->mtx.row[0].x), Max(Length(&tie->mtx.row[1].x), Length(&tie->mtx.row[2].x)));
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&tie->center, &tie->mtx, &center);
            tie->radius = scale * radius;
            if (tie->flags & 0x80) {
                if (IsSmall(*tie).value) {
                    tie->flags |= 0x100;
                }
                tie->callbacks = D_L24_0025C828;
            } else {
                tie->callbacks = 0;
            }

            lights = source->lights;
            lightCount = source->lightCount;
            for (i = 0; i != listCount; i++) {
                const TieSource *other = g_gcs_world.ties[firstLit[i]].source;
                const NodeLight *b = other->lights;

                if (lightCount == other->lightCount) {
                    int j;

                    for (j = 0; j != lightCount; j++) {
                        if (LightsDiffer(lights[j], b[j]).value) {
                            break;
                        }
                    }
                    if (j == lightCount) {
                        break;
                    }
                }
            }
            if (i == listCount) {
                i = listCount;
                firstLit[listCount++] = tie - g_gcs_world.ties;
                g_gcs_world.lightLists[i] = lightData;
                lightData = GCSWORLD_CreateLightCallList__FPUiiPC9NodeLighti(lightData, (lightData - g_gcs_world.lightData - 1) * 4, lights, lightCount);
            }
            tie->lightList = (unsigned char)i;
            tie++;
            source = (TieSource *)&source->lights[source->lightCount];
        }
        count = tie - first;
        if (count != 0) {
            qsort(first, count, sizeof(Tie), GCSWORLD_CompareTieInstancesByMaterial__FPCvT0);
            group->type = type;
            group->ties = first;
            group->count = count;
            LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&group->model, mesh);
            group++;
        }
    }
    g_gcs_world.lightListCount = listCount;
    g_gcs_world.tieCount = tie - g_gcs_world.ties;
    g_gcs_world.groupCount = group - g_gcs_world.groups;
    GCSWORLD_RefreshTies__Fv();
}
