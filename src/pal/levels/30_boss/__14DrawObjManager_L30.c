/* __14DrawObjManager -- 1956 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Constructor of the draw object manager: constructs the objects and the vertices,
 * sets the first matrix to the identity, allocates the mesh memory and creates the
 * built-in materials with their blending, culling and depth modes.
 * The retail code reads the flags of both maps before anything sets them, to clear
 * their bit 0. It also performs these redundant operations: a loop over the matrices
 * whose body is empty; pointers cleared and then overwritten (the data of both maps,
 * the mesh memory, the materials); the depth write of m10 disabled a second time
 * after m14 is created, where m14 was probably meant; and, for the two 2D materials,
 * a test register stored when the depth write is disabled and overwritten when the
 * depth function is set, after one test of the depth write that was just disabled.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y; } AVec2;
typedef unsigned long u64;                  /* 64 bits on the EE */
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[4];
    int id;                                 /* 0x14 */
    char pad_18[0x18];
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct DrawVert {
    AVec3 pos;                              /* 0x00 */
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

typedef struct DrawObj {
    DrawVert *verts;                        /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
    APERGBA color;                          /* 0x08 */
    AglTexture *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    unsigned short nVerts;                  /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned char colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct BinMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const void *name;                       /* 0x0C */
    void *data;                             /* 0x10 */
    int flags;                              /* 0x14 */
    int f18;                                /* 0x18 */
} BinMap;

typedef struct Scissor {
    unsigned short x, y, w, h;
} Scissor;

typedef struct StreamTxt {
    int id;                                 /* 0x00 */
    AglTexture *texture;                    /* 0x04 */
} StreamTxt;

typedef struct StreamTable {
    const char **names;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
} StreamTable;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    u64 flags;                              /* 0x00 */
    union {
        u64 bits;                           /* 0x08: bit 0 = depth write, then the depth test */
        struct {
            u64 write : 1;
            u64 func : 16;
            u64 rest : 47;
        } depth;                            /* 0x08 */
        struct {
            int depth;                      /* 0x08 */
            unsigned short cull;            /* 0x0C */
        } part;
    } mode;
    u64 alpha;                              /* 0x10 */
    u64 pad_18;
    u64 test;                               /* 0x20 */
} RenderState;

typedef struct PrimMaterial {
    char pad_00[0x58];
    RenderState state;                      /* 0x58 */
    char pad_80[4];
} PrimMaterial;

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x500];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x500];
    BinMap drawOrder;                       /* the objects to draw, by layer */
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1800];
    int nVert;                              /* +0x00 */
    PrimMaterial *defMaterial;              /* +0x04 */
    PrimMaterial *material2D;               /* +0x08 */
    PrimMaterial *m0C;
    PrimMaterial *m10;
    PrimMaterial *m14;
    PrimMaterial *m18;
    PrimMaterial *hackMaterial2D;           /* +0x1C */
    PrimMaterial *plainMaterial;            /* +0x20 */
    PrimMaterial *m24;
    PrimMaterial *m28;
    BinMap materialMap;                     /* the materials, by identifier */
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    int fontTex[2];                         /* +0x58 */
    AglTexture *mapHidden;                  /* +0x60 */
    AglTexture *mapReveal;                  /* +0x64 */
    unsigned char levelLoaded;              /* +0x68 */
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;                      /* +0x83 */
    unsigned char useHackColor;             /* +0x87 */
    unsigned char useHackMaterial;          /* +0x88 */
    unsigned char hackLayer;                /* +0x89 */
    unsigned char useHackLayer;             /* +0x8A */
    unsigned char vignette;                 /* +0x8B */
    Scissor scissor[8];                     /* +0x8C */
    unsigned char scissorOn;                /* +0xCC */
    unsigned char nScissor;                 /* +0xCD */
    unsigned short nScissored;              /* +0xCE */
    StreamTxt stream[2];                    /* +0xD0 */
    StreamTable streamTable[2];             /* +0xE0 */
    int wF0;
    AglTexture *hackInst[4];                /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern const AVec2 _10AVec2Const$ZERO;
extern const AVec3 _10AVec3Const$ZERO;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern const AMtx _9AMtxConst$IDENTITY;
extern const char D_L30_002898A8[];
extern const char D_L30_002898F8[];
extern void *__7DrawObj(DrawObj *self);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(BinMap *map);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void *memset(void *dst, int value, unsigned int size);
extern AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);
extern PrimMaterial *CreateMaterial__10AglPrimMgrP10AglTexture(AglTexture *texture);
extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int value);

typedef struct MapEntry {
    int key;                                /* 0x00 */
    int value;                              /* 0x04 */
} MapEntry;

static __inline__ void ReserveMap(BinMap *map, int capacity)
{
    map->count = 0;
    map->flags &= ~1;
    map->f08 = 0;
    map->data = 0;
    map->f18 = 0;
    map->capacity = capacity;
    map->elemSize = sizeof(MapEntry);
    map->data = BucketAlloc__6ApeMemUi(capacity * sizeof(MapEntry));
}

/* The map that sorts the objects to draw by layer. */
static __inline__ void ConstructOrderMap(BinMap *map, int capacity)
{
    ReserveMap(map, capacity);
    map->name = D_L30_002898A8;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(map);
}

/* The map of materials by identifier. */
static __inline__ void ConstructMaterialMap(BinMap *map, int capacity)
{
    ReserveMap(map, capacity);
    map->name = D_L30_002898F8;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(map);
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    AVec3 r0 = src->row[0];
    AVec3 r1 = src->row[1];
    AVec3 r2 = src->row[2];
    AVec3 r3 = src->row[3];

    dst->row[0] = r0;
    dst->row[1] = r1;
    dst->row[2] = r2;
    dst->row[3] = r3;
}

/* A matrix starts uninitialized. */
static __inline__ void ConstructMtx(AMtx *mtx)
{
}

static __inline__ void ConstructVert(DrawVert *vert)
{
    vert->pos = _10AVec3Const$ZERO;
    vert->uv.x = _10AVec2Const$ZERO.x;
    vert->uv.y = _10AVec2Const$ZERO.y;
    vert->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void ConstructScissor(Scissor *scissor)
{
    scissor->x = 0;
    scissor->y = 0;
    scissor->w = 0;
    scissor->h = 0;
}

static __inline__ u64 DepthWrite(const RenderState *state) { return state->mode.bits & 1; }

/* Builds the test register: the depth function, and no depth write when it is off. */
static __inline__ void UpdateTest(RenderState *state)
{
    if (DepthWrite(state)) {
        state->test = 0x10000 | (u64)((int)(state->mode.bits >> 1) & 0xFFFF) << 17;
    } else {
        state->test = 0x11001 | (u64)((int)(state->mode.bits >> 1) & 0xFFFF) << 17;
    }
}

static __inline__ void DisableDepthWrite(RenderState *state)
{
    state->mode.depth.write = 0;
    UpdateTest(state);
}

/* Sets the depth function; with 1 the depth test always passes. */
static __inline__ void SetDepthFunc(RenderState *state, int func)
{
    state->mode.depth.func = func;
    UpdateTest(state);
}

/* Sets the first pass blending and keeps the second pass. */
static __inline__ void SetAlpha(RenderState *state, u64 alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

/* Sets the blending mode with the matching factors of the first pass. */
static __inline__ void SetBlend(RenderState *state, int mode)
{
    u64 alpha;

    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, mode);
    switch (mode) {
    case 0:
    case 1:
    default:
        alpha = 0x8000000064UL;
        break;
    case 2:
        alpha = 0x44;
        break;
    case 3:
        alpha = 0x48;
        break;
    case 4:
        alpha = 0x42;
        break;
    }
    SetAlpha(state, alpha);
}

static __inline__ void ResetStreamEntry(DrawObjManager *mgr, int i)
{
    mgr->stream[i].id = -1;
    mgr->stream[i].texture = 0;
    mgr->streamTable[i].names = 0;
    mgr->streamTable[i].count = 0;
}

DrawObjManager *__14DrawObjManager(DrawObjManager *self)
{
    AglTexture *texture;
    DrawObj *obj;
    DrawVert *vert;
    Scissor *scissor;
    int obj3DLeft;
    int obj2DLeft;
    int mtxLeft;
    int vertLeft;
    int scissorLeft;
    unsigned int i;
    unsigned int j;

    obj = self->obj3D;
    for (obj3DLeft = 0x500 - 1; obj3DLeft != -1; obj3DLeft--) {
        __7DrawObj(obj);
        obj++;
    }
    obj = self->obj2D;
    for (obj2DLeft = 0x2BC - 1; obj2DLeft != -1; obj2DLeft--) {
        __7DrawObj(obj);
        obj++;
    }
    for (mtxLeft = 0x500 - 1; mtxLeft != -1; mtxLeft--) {
        ConstructMtx(&self->mtx[mtxLeft]);
    }
    ConstructOrderMap(&self->drawOrder, 0x500);
    self->n3D = 0;
    self->n2D = 0;
    self->nMesh = 0;
    self->nMtx = 1;
    vert = self->vert;
    for (vertLeft = 0x1800 - 1; vertLeft != -1; vertLeft--) {
        ConstructVert(vert);
        vert++;
    }
    self->nVert = 0;
    self->defMaterial = 0;
    self->material2D = 0;
    self->m0C = 0;
    self->m10 = 0;
    self->m14 = 0;
    self->m18 = 0;
    self->hackMaterial2D = 0;
    self->plainMaterial = 0;
    self->m24 = 0;
    self->m28 = 0;
    ConstructMaterialMap(&self->materialMap, 0x40);
    self->meshStart = 0;
    self->meshEnd = 0;
    self->mapHidden = 0;
    self->mapReveal = 0;
    self->levelLoaded = 0;
    self->b69 = 1;
    self->b6A = 1;
    self->b6B = 1;
    self->w6C = 0;
    self->w70 = 0;
    self->b74 = 0;
    self->w78 = 0;
    self->w7C = 0;
    self->b80 = 0;
    self->b81 = 1;
    self->b82 = 0;
    self->hackColor = _12ApeRGBAConst$WHITE;
    self->useHackColor = 0;
    self->useHackMaterial = 0;
    self->hackLayer = 0x1E;
    self->useHackLayer = 0;
    self->vignette = 0;
    scissor = self->scissor;
    for (scissorLeft = 7; scissorLeft != -1; scissorLeft--) {
        ConstructScissor(scissor);
        scissor++;
    }
    self->scissorOn = 0;
    self->nScissor = 0;
    self->nScissored = 0;
    self->wF0 = 0;
    self->hackMode = 1;
    self->dropObjs = 0;
    self->dropRate = 0.0f;
    _14DrawObjManager$s_singletonInstance.instance = self;
    self->meshStart = _Alloc__6ApeMemUi10ApeMemPooli(0x6400, 0, 16);
    self->meshEnd = self->meshStart + 0x6400;
    self->meshCur = self->meshStart;
    self->meshTop = self->meshEnd;
    memset(self->meshStart, 0, 0x6400);
    texture = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0);
    self->defMaterial = CreateMaterial__10AglPrimMgrP10AglTexture(texture);
    self->plainMaterial = CreateMaterial__10AglPrimMgrP10AglTexture(0);
    self->plainMaterial->state.mode.part.cull = 2;
    self->m0C = CreateMaterial__10AglPrimMgrP10AglTexture(texture);
    SetBlend(&self->m0C->state, 0);
    self->m10 = CreateMaterial__10AglPrimMgrP10AglTexture(texture);
    self->m10->state.mode.part.cull = 2;
    SetBlend(&self->m10->state, 3);
    DisableDepthWrite(&self->m10->state);
    self->m14 = CreateMaterial__10AglPrimMgrP10AglTexture(0);
    self->m14->state.mode.part.cull = 2;
    SetBlend(&self->m14->state, 3);
    DisableDepthWrite(&self->m10->state);
    self->m18 = CreateMaterial__10AglPrimMgrP10AglTexture(texture);
    SetBlend(&self->m18->state, 3);
    DisableDepthWrite(&self->m18->state);
    self->material2D = CreateMaterial__10AglPrimMgrP10AglTexture(texture);
    self->material2D->state.mode.part.cull = 2;
    SetBlend(&self->material2D->state, 2);
    DisableDepthWrite(&self->material2D->state);
    SetDepthFunc(&self->material2D->state, 1);
    self->hackMaterial2D = CreateMaterial__10AglPrimMgrP10AglTexture(0);
    self->hackMaterial2D->state.mode.part.cull = 2;
    SetBlend(&self->hackMaterial2D->state, 2);
    DisableDepthWrite(&self->hackMaterial2D->state);
    SetDepthFunc(&self->hackMaterial2D->state, 1);
    self->m24 = CreateMaterial__10AglPrimMgrP10AglTexture(texture);
    SetBlend(&self->m24->state, 4);
    self->m28 = CreateMaterial__10AglPrimMgrP10AglTexture(0);
    SetBlend(&self->m28->state, 4);
    CopyMtx(&self->mtx[0], &_9AMtxConst$IDENTITY);
    for (i = 0; i < 2; i++) {
        ResetStreamEntry(self, i);
    }
    for (j = 0; j < 4; j++) {
        self->hackInst[j] = 0;
    }
    return self;
}
