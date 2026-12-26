/* Load__12ApeLevelInstP11ApeLevelDefP15AglRenderTarget -- 1908 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a level: first the levels it includes, then its scenes and its animations. Sets up the two
 * cameras of the level, from the game camera, else the first one of the scenes, else looking at the
 * origin. Then applies the atmospherics of the other levels it names and its own, and makes the
 * templates of its geometry. The free list of the camera definitions is created on first use. As in the
 * retail code, the method table of its base class is stored first and then replaced without being read,
 * a level definition that is found is looked up a second time, the fourth components of the two points
 * of the camera are never set but are subtracted and copied with the others, and the intermediate
 * vectors of the camera matrix are stored and never read.
 */

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList ApeFreeList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int f24;                                /* 0x24 */
    int f28, f2C, f30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
};

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
    void (*notify)();                       /* 0x08 */
    void *notifyArg;                        /* 0x0C */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    u32 type : 6;                           /* 0x02 */
    u32 id : 22;                            /* 0x04 */
    u32 flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->f24 = 0;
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

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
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

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef struct ApeWorld ApeWorld;
typedef struct ApeAnimationLibrary ApeAnimationLibrary;
typedef struct AglRenderTarget AglRenderTarget;

typedef struct HashArray {
    unsigned int *items;                    /* 0x00 */
    unsigned short count;                   /* 0x04 */
    char pad_06[0xE];
} HashArray;

typedef struct NameArray {
    char **items;                           /* 0x00 */
    unsigned short count;                   /* 0x04 */
    char pad_06[0xE];
} NameArray;

typedef struct ApeLevelDef {
    char pad_000[0x80];
    HashArray includes;                     /* 0x080 */
    NameArray atmospherics;                 /* 0x094 */
    char pad_0A8[0x28];
    NameArray animations;                   /* 0x0D0 */
    HashArray animationLibraries;           /* 0x0E4 */
} ApeLevelDef;

typedef struct ApeCameraDef {
    char pad_00[0x60];
    unsigned int nameHash;                  /* 0x60 */
} ApeCameraDef;

typedef struct ApeCameraInstance {
    ApeBaseObj base;                        /* 0x000 */
    AMtx matrix;                            /* 0x010 */
    char pad_050[0x100];
    float fieldOfView;                      /* 0x150 */
} ApeCameraInstance;

typedef struct ApeLevelInst {
    ApeWorld *world;                        /* 0x00 */
    ApeCameraInstance *viewCamera;          /* 0x04 */
    ApeCameraInstance *camera;              /* 0x08 */
} ApeLevelInst;

typedef struct LevelDefEntry {
    unsigned int key;                       /* 0x00 */
    ApeLevelDef *value;                     /* 0x04 */
} LevelDefEntry;

typedef struct LevelDefMap {
    char pad_00[0x10];
    LevelDefEntry *items;                   /* 0x10 */
    char pad_14[8];
    int current;                            /* 0x1C */
} LevelDefMap;

typedef struct AMtx33 { AVec3 r[3]; } AMtx33;

/* A hashed name. The original is a C++ class that is always kept in memory; the empty tail stands for that
   and is not a known field. */
typedef struct HashKey {
    unsigned int hash;                      /* 0x00 */
    char text[0];
} HashKey;

extern unsigned char _11ApeProfiler$s_profiling;
extern LevelDefMap _11ApeLevelDef$s_levelDef;
extern WorldMgrRef _t12ApeTWorldMgr1Z12ApeCameraDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z12ApeCameraDef[];
extern const AMtx33 _11AMtx33Const$IDENTITY;
extern const AVec3 _10AVec3Const$ZERO;

/* "Load include files" */
extern const char D_FE_00112128[];

/* "Could not find included level def matching hash 0x%08x" */
extern const char D_FE_001121C8[];

/* "Load scene files" */
extern const char D_FE_00112200[];

/* "Load animation files" */
extern const char D_FE_00112218[];

/* "Camera setup" */
extern const char D_FE_00112230[];

/* the name of the allocator */
extern const char D_FE_00112240[];

/* "Camera_Game" */
extern const char D_FE_00112298[];

/* "Setting atmospherics" */
extern const char D_FE_001122A8[];

extern void Begin__11ApeProfilerPCc(const char *name);
extern void End__11ApeProfiler(void);
extern int FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(LevelDefMap *map, const unsigned int *key, int *index);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern void LoadSceneFiles__12ApeLevelInstP11ApeLevelDef(ApeLevelInst *self, ApeLevelDef *def);
extern ApeAnimationLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern struct ApeAnimDef *LoadAnimation__19ApeAnimationLibraryPcUi(ApeAnimationLibrary *self, char *name, unsigned int hash);
extern int Load__8ApeWorldPCcb(ApeWorld *self, const char *path, int async);
extern ApeCameraInstance *Create__20ApeCameraInstanceMgrP11ApeIDefBase(void *def);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern ApeCameraDef *GetFirstObject__t12ApeTFreeList1Z12ApeCameraDef(ApeFreeList *self);
extern ApeCameraDef *GetNextObject__t12ApeTFreeList1Z12ApeCameraDefP12ApeCameraDef(ApeFreeList *self, ApeCameraDef *object);
extern AMtx *__4AMtxRC6AMtx33RC5AVec3(AMtx *self, const AMtx33 *rotation, const AVec3 *position);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(void *self);

extern void ApplyAtmospherics__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetbT3(ApeLevelInst *self, ApeLevelDef *def,
    AglRenderTarget *target, int force, int skipLoad);

extern void ConstructGeomTemplates__12ApeLevelInstP11ApeLevelDef(ApeLevelInst *self, ApeLevelDef *def);

static __inline__ unsigned char IsProfiling(void)
{
    return _11ApeProfiler$s_profiling;
}

static __inline__ void ProfileEnd(void)
{
    if (IsProfiling()) {
        End__11ApeProfiler();
    }
}

/* The number of elements, as stored. */
static __inline__ unsigned short HashCount(const HashArray *array)
{
    return array->count;
}

/* Whether the array has an element with this index. */
static __inline__ unsigned char IsValidHash(const HashArray *array, unsigned int index)
{
    return index < HashCount(array);
}

static __inline__ unsigned int *HashPlace(const HashArray *array, unsigned int index)
{
    return &array->items[index];
}

static __inline__ char **NamePlace(const NameArray *array, unsigned int index)
{
    return &array->items[index];
}

static __inline__ unsigned int HashAt(const HashArray *array, unsigned int index)
{
    return *HashPlace(array, index);
}

static __inline__ char *NameAt(const NameArray *array, unsigned int index)
{
    return *NamePlace(array, index);
}

static __inline__ unsigned short NameCount(const NameArray *array)
{
    return array->count;
}

static __inline__ unsigned char IsValidName(const NameArray *array, unsigned int index)
{
    return index < NameCount(array);
}

static __inline__ unsigned char IsEmpty(const NameArray *array)
{
    return NameCount(array) == 0;
}

static __inline__ unsigned char SelectLevelDef(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ ApeLevelDef *GetLevelDef(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index == -1) {
        return 0;
    }
    map->current = index;
    return map->items[index].value;
}

static __inline__ ApeLevelDef *FindLevelDef(unsigned int key)
{
    if (SelectLevelDef(&_11ApeLevelDef$s_levelDef, &key)) {
        return GetLevelDef(&_11ApeLevelDef$s_levelDef, &key);
    }
    return 0;
}

static __inline__ ApeLevelDef *FindLevelDefByName(const char *name)
{
    unsigned int key = GenerateHash32__7ApeHashPCc(name);

    if (SelectLevelDef(&_11ApeLevelDef$s_levelDef, &key)) {
        return GetLevelDef(&_11ApeLevelDef$s_levelDef, &key);
    }
    return 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z12ApeCameraDef;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC0, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00112240);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

static __inline__ ApeCameraDef *FirstObject(WorldMgr *mgr)
{
    return GetFirstObject__t12ApeTFreeList1Z12ApeCameraDef(GetAllocator(mgr));
}

static __inline__ ApeCameraDef *NextObject(WorldMgr *mgr, ApeCameraDef *object)
{
    return GetNextObject__t12ApeTFreeList1Z12ApeCameraDefP12ApeCameraDef(mgr->allocator, object);
}

static __inline__ unsigned char SameHash(const unsigned int *a, unsigned int b)
{
    return *a == b;
}

static __inline__ ApeCameraDef *FindObject(WorldMgr *mgr, const HashKey *name)
{
    ApeCameraDef *def;

    for (def = FirstObject(mgr); def != 0; def = NextObject(mgr, def)) {
        if (SameHash(&def->nameHash, name->hash)) {
            return def;
        }
    }
    return 0;
}

static __inline__ ApeCameraDef *FindCamera(const HashKey *name)
{
    return FindObject(_t12ApeTWorldMgr1Z12ApeCameraDef$s_pInst.instance, name);
}

static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Difference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void Negative(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuNeg(EeVuLoad(a)));
}

static __inline__ void SetCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void Normalize(AVec3 *v)
{
    float scale;

    scale = EeRsqrt(1.0f, EeDot3(v->x, v->y, v->z, v->x, v->y, v->z));
    __aml__5AVec3f(v, scale);
}

static __inline__ void ConstructVec(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The opposite of the difference of two vectors. */
static __inline__ void SetNegativeDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;
    AVec3 d;

    Difference(&d, a, b);
    Negative(&t, &d);
    Assign(out, &t);
}

/* The matrix of a camera at one point that looks at another one. */
static __inline__ void LookAt(AMtx *out, const AVec3 *eye, const AVec3 *target)
{
    SetNegativeDifference(Row(out, 2), target, eye);
    Normalize(Row(out, 2));
    SetCross(Row(out, 0), Row(out, 1), Row(out, 2));
    Normalize(Row(out, 0));
    SetCross(Row(out, 1), Row(out, 2), Row(out, 0));
    Assign(Row(out, 3), eye);
}

static __inline__ void CopyMtx(AMtx *out, const AMtx *m)
{
    vfreg r0 = EeVuLoad(&m->r[0]);
    vfreg r1 = EeVuLoad(&m->r[1]);
    vfreg r2 = EeVuLoad(&m->r[2]);
    vfreg r3 = EeVuLoad(&m->r[3]);

    ((VfMem *)&out->r[0])->v = r0;
    ((VfMem *)&out->r[1])->v = r1;
    ((VfMem *)&out->r[2])->v = r2;
    ((VfMem *)&out->r[3])->v = r3;
}

static __inline__ void SetMatrix(ApeCameraInstance *self, const AMtx *matrix)
{
    CopyMtx(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

static __inline__ void SetFieldOfView(ApeCameraInstance *self, float angle)
{
    self->fieldOfView = angle;
}

static __inline__ void SetDef(ApeCameraInstance *self, ApeCameraDef *def)
{
    self->base.vtbl[9].func((char *)self + self->base.vtbl[9].delta, def);
}

void Load__12ApeLevelInstP11ApeLevelDefP15AglRenderTarget(ApeLevelInst *self, ApeLevelDef *def, AglRenderTarget *target)
{
    if (self->world == 0) {
        return;
    }
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00112128);
    }
    {
        unsigned int i;

        for (i = 0; IsValidHash(&def->includes, i); i++) {
            unsigned int hash = HashAt(&def->includes, i);
            ApeLevelDef *included = FindLevelDef(hash);

            if (included != 0) {
                Load__12ApeLevelInstP11ApeLevelDefP15AglRenderTarget(self, included, target);
            } else {
                Warn__6ApeLogPCce(D_FE_001121C8, hash);
            }
        }
    }
    ProfileEnd();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00112200);
    }
    LoadSceneFiles__12ApeLevelInstP11ApeLevelDef(self, def);
    ProfileEnd();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00112218);
    }
    {
        unsigned int i;

        for (i = 0; IsValidName(&def->animations, i); i++) {
            unsigned int library = HashAt(&def->animationLibraries, i);
            char *name = NameAt(&def->animations, i);

            if (library != 0) {
                LoadAnimation__19ApeAnimationLibraryPcUi(GetAnimationLibrary__19ApeAnimationLibraryUi(library), name, library);
            } else {
                Load__8ApeWorldPCcb(self->world, name, 0);
            }
        }
    }
    ProfileEnd();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_00112230);
    }
    if (self->camera == 0) {
        self->camera = Create__20ApeCameraInstanceMgrP11ApeIDefBase(0);
    }
    if (self->viewCamera == 0) {
        self->viewCamera = Create__20ApeCameraInstanceMgrP11ApeIDefBase(0);
    }
    {
        HashKey name;
        ApeCameraDef *camera;

        name.hash = GenerateHash32__7ApeHashPCc(D_FE_00112298);
        camera = FindCamera(&name);
        if (camera == 0) {
            camera = FirstObject(_t12ApeTWorldMgr1Z12ApeCameraDef$s_pInst.instance);
        }
        if (camera != 0) {
            SetDef(self->camera, camera);
            SetDef(self->viewCamera, camera);
        } else {
            AVec3 eye;
            AVec3 origin;
            AMtx matrix;

            ConstructVec(&eye, 0.0f, 0.0f, 7.0f);
            ConstructVec(&origin, 0.0f, 0.0f, 0.0f);
            __4AMtxRC6AMtx33RC5AVec3(&matrix, &_11AMtx33Const$IDENTITY, &_10AVec3Const$ZERO);
            LookAt(&matrix, &eye, &origin);
            SetMatrix(self->camera, &matrix);
            SetMatrix(self->viewCamera, &matrix);
            SetFieldOfView(self->camera, 55.0f);
            SetFieldOfView(self->viewCamera, 55.0f);
        }
    }
    ProfileEnd();
    if (IsProfiling()) {
        Begin__11ApeProfilerPCc(D_FE_001122A8);
    }
    {
        unsigned int i;

        for (i = 0; IsValidName(&def->atmospherics, i); i++) {
            ApeLevelDef *other = FindLevelDefByName(NameAt(&def->atmospherics, i));

            if (other != 0) {
                if (i == 0) {
                    ApplyAtmospherics__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetbT3(self, other, target, 1, 0);
                } else {
                    ApplyAtmospherics__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetbT3(self, other, target, 0, 0);
                }
            }
        }
    }
    if (IsEmpty(&def->atmospherics)) {
        ApplyAtmospherics__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetbT3(self, def, target, 1, 1);
    } else {
        ApplyAtmospherics__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetbT3(self, def, target, 0, 1);
    }
    ConstructGeomTemplates__12ApeLevelInstP11ApeLevelDef(self, def);
    ProfileEnd();
}
