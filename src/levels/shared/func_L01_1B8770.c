/* func_L01_1B8770 -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finishes a loaded shrub class: resolves its mesh, creates a geometry instance
 * with the matrix and scale of every shrub that is not ignored, and loads the
 * collision mesh of the class.
 * The parameter `levelName` is ignored.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef union { u128 q; VEC3 v; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;

typedef struct ApeGeomDef ApeGeomDef;
typedef struct CollisionMesh CollisionMesh;
typedef struct WadFileHeader WadFileHeader;
typedef struct ApeWorld ApeWorld;

typedef struct ApeGeomInstance {
    char pad_00[0x10];
    AMtx mtx;                               /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                            /* 0x90 */
    struct {
        unsigned long long low : 34;
        unsigned long long scaled : 1;
        unsigned long long high : 29;
    } flags;                                /* 0xA0 */
} ApeGeomInstance;

struct ShrubClass;

/* One placed shrub, followed by eight bytes for each of its parts. */
typedef struct Shrub {
    VEC4 row[4];                            /* 0x00 */
    struct ShrubClass *owner;               /* 0x40 */
    ApeGeomInstance *instance;              /* 0x44 */
    char pad_48[9];
    unsigned char partCount;                /* 0x51 */
    char pad_52[2];
} Shrub;

typedef struct ShrubClass {
    unsigned int nameSignature;             /* 0x00 */
    unsigned int mesh;                      /* 0x04: signature, then handle */
    CollisionMesh *collision;               /* 0x08: signature, then mesh */
    char pad_0C[4];
    Shrub *shrubs;                          /* 0x10 */
    unsigned int shrubCount;                /* 0x14 */
} ShrubClass;

typedef struct ApeLevelInst {
    ApeWorld *world;                        /* 0x00 */
} ApeLevelInst;

typedef struct McpGlobals {
    char pad_00[0x1C09C];
    ApeLevelInst *level;                    /* 0x1C09C */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;

typedef struct CountRef { unsigned short value; } CountRef;

extern McpGlobalsRef g_pMcpGlobals;
extern const AVec3 _10AVec3Const$ONE;
extern CountRef s_ShrubIgnoreCount;
extern unsigned short s_ShrubStartIndex[];
extern float fabsf(float x);
extern unsigned int func_L01_1B8E58(unsigned int signature, int type, unsigned int nameSignature);
extern ApeGeomDef *GDEMESH_GetMesh__Fi(int handle);
extern int LOADER_inShrubIgnoreList__FUsUsPUs(unsigned short shrubClass, unsigned short index, unsigned short *starts);
extern ApeGeomInstance *Create__18ApeGeomInstanceMgrP10ApeGeomDef(ApeGeomDef *def);
extern void RegisterResource__8ApeWorldP10ApeBaseObj(ApeWorld *self, void *object);
extern void CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *scale);
extern AMtx *Normalize__4AMtx(AMtx *self);
extern void Dirty__6ApeObj(ApeGeomInstance *object);
extern WadFileHeader *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);
extern CollisionMesh *LOADER_LoadColMesh__FP15WAD_FILE_HEADER(WadFileHeader *header);
extern void COLDRAW_Init__FP13CollisionMesh(CollisionMesh *mesh);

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

static __inline__ void SetRow(VEC3 *v, const VEC4 *a)
{
    float x = a->x; float y = a->y; float z = a->z;
    v->x = x; v->y = y; v->z = z;
}

static __inline__ VEC3 *Row(AMtx *m, int i)
{
    return &m->row[i].v;
}

static __inline__ void FillRows(AMtx *m, const Shrub *shrub)
{
    SetRow(Row(m, 0), &shrub->row[0]);
    SetRow(Row(m, 1), &shrub->row[1]);
    SetRow(Row(m, 2), &shrub->row[2]);
    SetRow(Row(m, 3), &shrub->row[3]);
}

static __inline__ void FromShrub(AMtx *m, const Shrub *shrub)
{
    AMtx rows;

    FillRows(&rows, shrub);
    CopyMtx(m, &rows);
}

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(fabsf(a - b) < epsilon)) {
        return 0;
    }
    return 1;
}

typedef struct Bool8 { unsigned char value; } Bool8;

static __inline__ unsigned char IsNearVec(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon) && IsNear(a->v.z, b->v.z, epsilon);
    return near.value;
}

static __inline__ void Instance_SetMatrix(ApeGeomInstance *self, const AMtx *m)
{
    CopyMtx(&self->mtx, m);
    Dirty__6ApeObj(self);
}

static __inline__ void Instance_SetScale(ApeGeomInstance *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->flags.scaled = !IsNearVec(&self->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(self);
}

static __inline__ Shrub *NextShrub(Shrub *shrub)
{
    return (Shrub *)((char *)shrub + (shrub->partCount * 8 + sizeof(Shrub)));
}

/* Points every shrub of the class back to it. */
static __inline__ void SetOwner(ShrubClass *self)
{
    Shrub *shrub = self->shrubs;
    unsigned int i;

    for (i = 0; i < self->shrubCount; i++) {
        shrub->owner = self;
        shrub = NextShrub(shrub);
    }
}

void func_L01_1B8770(ShrubClass *self, const char *levelName)
{
    short index = 0;

    SetOwner(self);
    self->mesh = func_L01_1B8E58(self->mesh, 2, self->nameSignature);
    if (self->mesh != 0xFFFFFFFF) {
        ApeGeomDef *def = GDEMESH_GetMesh__Fi(self->mesh);
        Shrub *shrub = self->shrubs;
        unsigned int i;

        for (i = 0; i < self->shrubCount; i++) {
            if (!LOADER_inShrubIgnoreList__FUsUsPUs(s_ShrubIgnoreCount.value, index, s_ShrubStartIndex)) {
                AMtx matrix;

                shrub->instance = Create__18ApeGeomInstanceMgrP10ApeGeomDef(def);
                RegisterResource__8ApeWorldP10ApeBaseObj(g_pMcpGlobals.instance->level->world, shrub->instance);
                FromShrub(&matrix, shrub);
                {
                    AVec3 scale;

                    CalcScale__C4AMtxR5AVec3(&matrix, &scale);
                    Normalize__4AMtx(&matrix);
                    Instance_SetMatrix(shrub->instance, &matrix);
                    Instance_SetScale(shrub->instance, &scale);
                }
            }
            index++;
            shrub = NextShrub(shrub);
        }
    }
    s_ShrubIgnoreCount.value++;
    if (self->collision != 0) {
        self->collision = LOADER_LoadColMesh__FP15WAD_FILE_HEADER(
            LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE((unsigned int)self->collision, 7));
        if (self->collision != 0) {
            COLDRAW_Init__FP13CollisionMesh(self->collision);
        }
    }
}
