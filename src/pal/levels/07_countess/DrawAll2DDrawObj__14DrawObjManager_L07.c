/* DrawAll2DDrawObj__14DrawObjManager -- 1604 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the 2D objects of the frame from the lowest layer to the highest one:
 * sorts them, sets the scissor area, material, texture and matrix of each, and
 * writes its vertices to the command buffer, scaled to the safe zone. The
 * hacked-in geometry is rendered once, before the first object of a top layer.
 */

typedef struct { unsigned char r, g, b, a; } APERGBA;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef union { u128 q; struct { float x, y, z, w; } v; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;
typedef struct AglMaterial AglMaterial;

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
    AglMaterial *material;                  /* 0x0C */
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
        unsigned int isQuad : 1;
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
    const char *name;                       /* 0x0C */
    void *data;                             /* 0x10 */
    unsigned int flags;                     /* 0x14 */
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

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x109];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap order2D;                         /* 2D objects by layer */
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1000];
    int nVert;                              /* +0x00 */
    AglTexture *defMaterial;                /* +0x04 */
    AglTexture *material2D;                 /* +0x08 */
    void *m0C;
    void *m10;
    void *m14;
    void *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    void *m24;
    void *m28;
    BinMap textures;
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
    AglTexture *hackInst[4];        /* +0xF4 */
    int hackMode;                           /* +0x104 */
    unsigned char dropObjs;                 /* +0x108 */
    float dropRate;                         /* +0x10C */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
typedef struct MapEntry {
    int key;                                /* 0x00 */
    int value;                              /* 0x04 */
} MapEntry;


typedef struct ApeRect {
    unsigned short x, y, w, h;
} ApeRect;

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} AglGlobals;

typedef struct AglRenderTargetBase AglRenderTargetBase;

typedef struct McpGlobals {
    char pad_00[0x1C098];
    AglRenderTargetBase *hudTarget;         /* 0x1C098 */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;

/* A vertex of the command buffer. */
typedef struct AglPrimVertex {
    float x, y, z;                          /* 0x00 */
    APERGBA color;                          /* 0x0C */
    AVec2 uv;                               /* 0x10 */
} AglPrimVertex;

typedef struct AglPrimVertexWriter {
    AglPrimVertex *vert;                    /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short used;                    /* 0x06 */
} AglPrimVertexWriter;

typedef struct AglPrimCmndBuf AglPrimCmndBuf;
typedef struct AglPrimCmndBufRef { AglPrimCmndBuf *current; } AglPrimCmndBufRef;

extern AglPrimCmndBufRef _10AglPrimMgr$s_pCmndBuf;
extern AglGlobals gaglGlobals;
extern McpGlobalsRef g_pMcpGlobals;
extern float D_L07_00245F08;           /* depth of the 2D vertices */
extern void RenderBegin__19AglRenderTargetBase(AglRenderTargetBase *self);
extern void RenderEnd__19AglRenderTargetBase(AglRenderTargetBase *self);
extern void RenderHackGeoInstance__14DrawObjManager14RenderHackMode(DrawObjManager *mgr, int mode);
extern void Add__t10ApeTBinMap2ZiZiRCii(BinMap *map, const int *key, int value);
extern void Sort__t10ApeTBinMap2ZiZi(BinMap *map);
extern float GetSafeZoneLeftX__C14DrawObjManager(const void *self);
extern float GetSafeZoneTopY__C14DrawObjManager(const void *self);
extern float GetSafeZoneWidth__C14DrawObjManager(const void *self);
extern float GetSafeZoneHeight__C14DrawObjManager(const void *self);
extern void AddScissor__14AglPrimCmndBufP7ApeRect(AglPrimCmndBuf *self, const ApeRect *rect);
extern void AddMaterial__14AglPrimCmndBufP11AglMaterial(AglPrimCmndBuf *self, AglMaterial *material);
extern void AddTexture__14AglPrimCmndBufP10AglTexture(AglPrimCmndBuf *self, AglTexture *texture);
extern void AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(AglPrimCmndBuf *self, const AMtx *mtx);
/* The writer is returned through the first argument. */
extern AglPrimVertexWriter *BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(AglPrimVertexWriter *result, AglPrimCmndBuf *self, unsigned char type, int count);
extern void EndVertices__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern void AddSACVertexToCmdBuffer__14DrawObjManagerPvUiPC7DrawObjP19AglPrimVertexWriter(
    void *mesh, unsigned int count, const DrawObj *obj, AglPrimVertexWriter *writer);
extern void ExpandQuardListInCmdBuffer__14DrawObjManagerPC7DrawObjP19AglPrimVertexWriter(
    const DrawObj *obj, AglPrimVertexWriter *writer);

static __inline__ int MapValue(const BinMap *map, int i) { return ((MapEntry *)map->data)[i].value; }

static __inline__ int HasMesh(const DrawObj *obj) { return obj->mesh != 0; }
static __inline__ unsigned char IsColored(const DrawObj *obj) { return obj->flags.colored; }
static __inline__ unsigned char Layer(const DrawObj *const self) { return self->layer; }
static __inline__ int MapCount(const BinMap *map) { return map->count; }
static __inline__ DrawVert *GetVert(const DrawObj *obj, int i) { return &obj->verts[i]; }
static __inline__ int VertCount(const DrawObj *obj) { return obj->nVerts; }
static __inline__ void ClearMap(BinMap *map) { map->count = 0; }

static __inline__ float SafeWidth(void) { return GetSafeZoneWidth__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance); }
static __inline__ float SafeHeight(void) { return GetSafeZoneHeight__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance); }

/* From the 480 x 272 layout to the safe zone of the screen. */
static __inline__ float ToSafeX(float x)
{
    return x / 480.0f * GetSafeZoneWidth__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance) + GetSafeZoneLeftX__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance);
}

static __inline__ float ToSafeY(float y)
{
    return y / 272.0f * GetSafeZoneHeight__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance) + GetSafeZoneTopY__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance);
}

static __inline__ void SetRect(ApeRect *rect, unsigned short x, unsigned short y, unsigned short w, unsigned short h)
{
    rect->x = x;
    rect->y = y;
    rect->w = w;
    rect->h = h;
}

static __inline__ float ScissorX(const Scissor *area)
{
    return area->x / 480.0f * GetSafeZoneWidth__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance) + GetSafeZoneLeftX__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance);
}

static __inline__ float ScissorY(const Scissor *area)
{
    return area->y / 272.0f * GetSafeZoneHeight__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance) + GetSafeZoneTopY__C14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance);
}

static __inline__ float ScissorW(const Scissor *area)
{
    float width = SafeWidth();

    return area->w / 480.0f * width;
}

static __inline__ float ScissorH(const Scissor *area)
{
    float height = SafeHeight();

    return area->h / 272.0f * height;
}

static __inline__ void SetPosition(AglPrimVertexWriter *writer, float x, float y, float z)
{
    writer->vert->x = x;
    writer->vert->y = y;
    writer->vert->z = z;
}

static __inline__ void SetTexCoord(AglPrimVertexWriter *writer, const AVec2 *uv)
{
    writer->vert->uv.x = uv->x;
    writer->vert->uv.y = uv->y;
}

static __inline__ void CopyColor(APERGBA *self, const APERGBA *other)
{
    self->r = other->r;
    self->g = other->g;
    self->b = other->b;
    self->a = other->a;
}

static __inline__ void SetVertexColor(AglPrimVertexWriter *writer, const APERGBA *color)
{
    CopyColor(&writer->vert->color, color);
}

static __inline__ void NextVertex(AglPrimVertexWriter *writer)
{
    writer->vert++;
    writer->used++;
}

void DrawAll2DDrawObj__14DrawObjManager(DrawObjManager *const self)
{
    MapEntry entry;
    int scissoring;
    int restore;
    int i;
    int n;

    ClearMap(&self->order2D);
    for (n = 0; n < self->n2D; n++) {
        entry.key = (Layer(&self->obj2D[n]) << 24) + n;
        Add__t10ApeTBinMap2ZiZiRCii(&self->order2D, &entry.key, n);
    }
    scissoring = 0;
    restore = 0;
    Sort__t10ApeTBinMap2ZiZi(&self->order2D);
    for (i = 0; i < MapCount(&self->order2D); i++) {
        DrawObj *obj = &self->obj2D[MapValue(&self->order2D, i)];
        AglPrimCmndBuf *buf;

        if (VertCount(obj) < 2) {
            continue;
        }
        if (self->hackInst[0] != 0 && obj->layer >= 29 && self->hackMode == 3) {
            RenderEnd__19AglRenderTargetBase(g_pMcpGlobals.instance->hudTarget);
            RenderHackGeoInstance__14DrawObjManager14RenderHackMode(self, 3);
            RenderBegin__19AglRenderTargetBase(g_pMcpGlobals.instance->hudTarget);
            self->hackMode = 0;
        }
        buf = _10AglPrimMgr$s_pCmndBuf.current;
        if (obj->flags.scissorFirst) {
            scissoring = 1;
        }
        if (scissoring) {
            if (obj->flags.scissorOn) {
                ApeRect rect;
                const Scissor *area = &self->scissor[obj->scissor];

                SetRect(&rect, ScissorX(area), ScissorY(area), ScissorW(area), ScissorH(area));
                AddScissor__14AglPrimCmndBufP7ApeRect(buf, &rect);
            }
        } else if (restore) {
            AddScissor__14AglPrimCmndBufP7ApeRect(buf, 0);
            restore = 0;
        }
        if (obj->flags.scissorLast) {
            scissoring = 0;
            restore = 1;
        }
        AddMaterial__14AglPrimCmndBufP11AglMaterial(buf, obj->material);
        if (obj->texture != 0) {
            AddTexture__14AglPrimCmndBufP10AglTexture(buf, obj->texture);
        }
        AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(buf, obj->mtx);
        {
            AglPrimVertexWriter writer;

            BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(&writer, buf, obj->prim,
                                                          !obj->flags.isQuad ? VertCount(obj) : VertCount(obj) * 3);
            if (!HasMesh(obj)) {
                int j;

                for (j = 0; j < obj->nVerts; j++) {
                    const DrawVert *vert = GetVert(obj, j);

                    if (!obj->flags.f6) {
                        float x = ToSafeX(vert->pos.v.x);
                        float y = ToSafeY(vert->pos.v.y);

                        SetPosition(&writer, x, y, D_L07_00245F08);
                    } else {
                        int width = gaglGlobals.width;
                        int height = gaglGlobals.height;
                        float x = vert->pos.v.x / 480.0f * width;
                        float y = vert->pos.v.y / 272.0f * height;

                        SetPosition(&writer, x, y, D_L07_00245F08);
                    }
                    SetTexCoord(&writer, &GetVert(obj, j)->uv);
                    if (IsColored(obj)) {
                        SetVertexColor(&writer, &obj->color);
                    } else {
                        SetVertexColor(&writer, &GetVert(obj, j)->color);
                    }
                    NextVertex(&writer);
                }
            } else {
                AddSACVertexToCmdBuffer__14DrawObjManagerPvUiPC7DrawObjP19AglPrimVertexWriter(
                    obj->mesh, obj->nVerts, obj, &writer);
            }
            if (obj->flags.isQuad) {
                ExpandQuardListInCmdBuffer__14DrawObjManagerPC7DrawObjP19AglPrimVertexWriter(obj, &writer);
            }
            EndVertices__14AglPrimCmndBuf(buf);
        }
    }
}
