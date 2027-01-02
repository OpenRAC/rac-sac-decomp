/* DrawAll3DDrawObj__14DrawObjManager -- 780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the 3D objects of the frame sorted by layer: sets the material, texture
 * and matrix of each, and writes its vertices to the command buffer. Then draws
 * the effects objects.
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
    AglMaterial *material;                   /* 0x0C */
    char *mesh;                             /* 0x10 */
    unsigned short nVerts;                           /* 0x14 */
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
    DrawObj obj3D[0x200];
    DrawObj obj2D[0x320];
    AMtx mtx[0x200];
    BinMap order3D;                         /* 3D objects by layer */
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1400];
    int nVert;                              /* +0x00 */
    AglMaterial *defMaterial;                /* +0x04 */
    AglMaterial *material2D;                 /* +0x08 */
    void *m0C;
    void *m10;
    void *m14;
    void *m18;
    AglMaterial *hackMaterial2D;             /* +0x1C */
    AglMaterial *plainMaterial;              /* +0x20 */
    void *m24;
    void *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    int fontTex[0xD7];                         /* +0x58 */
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

typedef struct MapEntry {
    int key;                                /* 0x00 */
    int value;                              /* 0x04 */
} MapEntry;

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
extern void Add__t10ApeTBinMap2ZiZiRCii(BinMap *map, const int *key, int value);
extern void Sort__t10ApeTBinMap2ZiZi(BinMap *map);
extern void AddMaterial__14AglPrimCmndBufP11AglMaterial(AglPrimCmndBuf *self, AglMaterial *material);
extern void AddTexture__14AglPrimCmndBufP10AglTexture(AglPrimCmndBuf *self, AglTexture *texture);
extern void AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(AglPrimCmndBuf *self, const AMtx *mtx);
/* The writer is returned through the first argument. */
extern AglPrimVertexWriter *BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(AglPrimVertexWriter *result, AglPrimCmndBuf *self, int type, int count);
extern void EndVertices__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern void AddSACVertexToCmdBuffer__14DrawObjManagerPvUiPC7DrawObjP19AglPrimVertexWriter(
    void *mesh, unsigned int count, const DrawObj *obj, AglPrimVertexWriter *writer);
extern void ExpandQuardListInCmdBuffer__14DrawObjManagerPC7DrawObjP19AglPrimVertexWriter(
    const DrawObj *obj, AglPrimVertexWriter *writer);
extern void DrawAllFXDrawObj__14DrawObjManager(DrawObjManager *self);

/* Sorts by layer, and by index within a layer. */
static __inline__ int SortKey(const DrawObj *obj, int i) { return (obj->layer << 24) + i; }
static __inline__ int MapValue(const BinMap *map, int i) { return ((MapEntry *)map->data)[i].value; }
static __inline__ int MapCount(const BinMap *map) { return map->count; }
static __inline__ void ClearMap(BinMap *map) { map->count = 0; }
static __inline__ int HasMesh(const DrawObj *obj) { return obj->mesh != 0; }
static __inline__ unsigned char IsColored(const DrawObj *obj) { return obj->flags.colored; }
static __inline__ DrawVert *GetVert(const DrawObj *obj, int i) { return &obj->verts[i]; }
static __inline__ int VertCount(const DrawObj *obj) { return obj->nVerts; }

/* The setters of the vertex being written. */
static __inline__ void SetX(AglPrimVertexWriter *writer, float x) { writer->vert->x = x; }
static __inline__ void SetY(AglPrimVertexWriter *writer, float y) { writer->vert->y = y; }
static __inline__ void SetZ(AglPrimVertexWriter *writer, float z) { writer->vert->z = z; }
static __inline__ void SetU(AglPrimVertexWriter *writer, float u) { writer->vert->uv.x = u; }
static __inline__ void SetV(AglPrimVertexWriter *writer, float v) { writer->vert->uv.y = v; }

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

void DrawAll3DDrawObj__14DrawObjManager(DrawObjManager *self)
{
    MapEntry entry;
    int i;
    int n;

    ClearMap(&self->order3D);
    for (n = 0; n < self->n3D; n++) {
        entry.key = SortKey(&self->obj3D[n], n);
        Add__t10ApeTBinMap2ZiZiRCii(&self->order3D, &entry.key, n);
    }
    Sort__t10ApeTBinMap2ZiZi(&self->order3D);
    for (i = 0; i < MapCount(&self->order3D); i++) {
        DrawObj *obj = &self->obj3D[MapValue(&self->order3D, i)];
        AglPrimCmndBuf *buf;
        AglMaterial *material;

        if (VertCount(obj) < 2) {
            continue;
        }
        buf = _10AglPrimMgr$s_pCmndBuf.current;
        material = obj->material;
        if (material == self->defMaterial && obj->texture == 0) {
            AddMaterial__14AglPrimCmndBufP11AglMaterial(buf, self->plainMaterial);
        } else {
            AddMaterial__14AglPrimCmndBufP11AglMaterial(buf, material);
            if (obj->texture != 0) {
                AddTexture__14AglPrimCmndBufP10AglTexture(buf, obj->texture);
            }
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

                    SetX(&writer, vert->pos.v.x);
                    SetY(&writer, vert->pos.v.y);
                    SetZ(&writer, vert->pos.v.z);
                    SetU(&writer, vert->uv.x);
                    SetV(&writer, vert->uv.y);
                    if (IsColored(obj)) {
                        SetVertexColor(&writer, &obj->color);
                    } else {
                        SetVertexColor(&writer, &vert->color);
                    }
                    NextVertex(&writer);
                }
                EndVertices__14AglPrimCmndBuf(buf);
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
    DrawAllFXDrawObj__14DrawObjManager(self);
}
