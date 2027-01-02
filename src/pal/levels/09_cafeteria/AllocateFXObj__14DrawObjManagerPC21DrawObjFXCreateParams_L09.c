/* AllocateFXObj__14DrawObjManagerPC21DrawObjFXCreateParams -- 756 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes the next free effects object of the current frame: copies the mesh
 * description, stores the world matrix, and builds the list of triangles sorted
 * back to front. Returns null when the frame is full or the memory runs out.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;
typedef struct { AVec3 row[4]; } AMtx;
struct AglTexture;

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
    const char *name;                       /* 0x0C */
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

/* A packed vertex of an effects mesh, and a triangle of them. */
typedef struct FXVert {
    unsigned short u, v;                    /* 0x00: 1/2048 of the texture */
    unsigned short color;                   /* 0x04: 4 bits each of A, B, G, R */
    unsigned short pad_06[3];
    VEC3 pos;                               /* 0x0C */
} FXVert;

typedef struct FXTri {
    FXVert vert[3];                         /* 0x00 */
} FXTri;

/* One object of the effects pass: a list of vertices drawn back to front. */
typedef struct DrawObjFX {
    unsigned short count;                   /* 0x00 */
    FXTri *tris;                            /* 0x04 */
    int texture;                            /* 0x08 */
    int depth;                              /* 0x0C */
    unsigned short *order;                  /* 0x10 */
    AMtx *mtx;                              /* 0x14 */
} DrawObjFX;

typedef struct DrawObjManager {
    int tex0;                               /* 0x00 */
    int tex1;                               /* 0x04 */
    DrawObj obj3D[0x200];
    DrawObj obj2D[0x320];
    AMtx mtx[0x200];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1800];
    int nVert;                              /* +0x00 */
    AglTexture *defMaterial;                /* +0x04 */
    AglTexture *material2D;                 /* +0x08 */
    AglTexture *m0C;
    AglTexture *m10;
    AglTexture *m14;
    AglTexture *m18;
    AglTexture *hackMaterial2D;             /* +0x1C */
    AglTexture *plainMaterial;              /* +0x20 */
    AglTexture *m24;
    AglTexture *m28;
    BinMap textures;
    char *meshStart;                        /* +0x48 */
    char *meshEnd;                          /* +0x4C */
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    /* The levels with the effects pass keep two frames of it. */
    DrawObjFX fx[2][16];                    /* 0x43918 */
    short nFX[2];                           /* 0x43C18 */
    char *fxStart[2];                       /* 0x43C1C */
    char *fxEnd[2];                         /* 0x43C24 */
    char *fxCur[2];                         /* 0x43C2C */
    char *extraStart;                       /* 0x43C34 */
    char *extraEnd;                         /* 0x43C38 */
    char *extraCur;                         /* 0x43C3C */
    signed char fxFrame;                    /* 0x43C40 */
    BinMap fxOrder;                         /* 0x43C44 */
    unsigned char fxHold;                   /* 0x43C60 */
    AglTexture *fxMaterial[2];              /* 0x43C64 */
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

extern void Add__t10ApeTBinMap2ZiZiRCii(BinMap *map, const int *key, int value);
extern void Sort__t10ApeTBinMap2ZiZi(BinMap *map);
static __inline__ void ClearMap(BinMap *map) { map->count = 0; }
static __inline__ int MapValue(const BinMap *map, int i) { return ((MapEntry *)map->data)[i].value; }
extern void *memset(void *dst, int value, unsigned int size);
typedef struct FXVec4 { float x, y, z, w; } FXVec4 __attribute__((aligned(16)));

/* The mesh given by the effects code. */
typedef struct FXMesh {
    FXVec4 center;                          /* 0x00 */
    unsigned short count;                   /* 0x10 */
    unsigned int texture;                   /* 0x14: texture index, or a texture definition */
    FXVec4 *centers;                        /* 0x18: one point per triangle */
    FXTri *tris;                            /* 0x1C */
} FXMesh;

typedef struct DrawObjFXCreateParams {
    const FXMesh *mesh;                     /* 0x00 */
    const AMtx *mtx;                        /* 0x04 */
} DrawObjFXCreateParams;

/* A texture definition, with its index in the texture tables. */
typedef struct FXTextureDef {
    char pad_00[0x74];
    unsigned short index;                   /* 0x74 */
} FXTextureDef;

/* The number of textures of one kind. */
typedef struct TxtCount { unsigned int value; } TxtCount;

extern TxtCount _14DrawObjManager$s_totalNumOfTxt;
extern int AllocateMtx__14DrawObjManagerRC7MATRIX4(DrawObjManager *self, const AMtx *mtx);
extern const AMtx *DISPLAY_GetViewMatrix__Fv(void);
extern const AMtx *DISPLAY_GetProjectionMatrix__Fv(void);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(AMtx *out, const AMtx *a, const AMtx *b);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(FXVec4 *out, const AMtx *mtx, const FXVec4 *v);
extern unsigned short *FX_GetTwoFrameMemory__FUi(unsigned int size);

static __inline__ void ClearFX(DrawObjFX *fx)
{
    memset(fx, 0, sizeof(*fx));
}

/* An index above the texture tables is really a pointer to a definition. */
static __inline__ int DefinitionIndex(unsigned int texture)
{
    return ((const FXTextureDef *)texture)->index;
}

static __inline__ void SetMesh(DrawObjFX *fx, const DrawObjFXCreateParams *params)
{
    fx->count = params->mesh->count;
    fx->tris = params->mesh->tris;
    if (params->mesh->texture > _14DrawObjManager$s_totalNumOfTxt.value) {
        fx->texture = DefinitionIndex(params->mesh->texture);
    } else {
        fx->texture = -1;
    }
}

static __inline__ void SetMtx(DrawObjFX *fx, const AMtx *mtx)
{
    DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

    fx->mtx = &mgr->mtx[AllocateMtx__14DrawObjManagerRC7MATRIX4(mgr, mtx)];
}

DrawObjFX *AllocateFXObj__14DrawObjManagerPC21DrawObjFXCreateParams(DrawObjManager *self, const DrawObjFXCreateParams *params)
{
    if (self->fxHold == 0) {
        self->fxHold = 2;
    }
    if (self->nFX[self->fxFrame] < 16) {
        FXVec4 center;
        AMtx view;
        AMtx clip;
        FXVec4 point;
        int depth;
        unsigned short count;
        unsigned short i;
        unsigned short k;
        int n = self->nFX[self->fxFrame];
        DrawObjFX *fx = self->fx[self->fxFrame];

        ClearFX(&fx[n]);
        SetMesh(&fx[n], params);
        SetMtx(&fx[n], params->mtx);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&view, params->mtx, DISPLAY_GetViewMatrix__Fv());
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&clip, &view, DISPLAY_GetProjectionMatrix__Fv());
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&center, &clip, &params->mesh->center);
        fx[n].depth = 0x80000000 - (int)(center.w * 1024.0f);
        count = fx[n].count > 0x60 ? 0x60 : fx[n].count;
        fx[n].order = FX_GetTwoFrameMemory__FUi(count * sizeof(*fx->order));
        if (fx[n].order != 0) {
            for (i = 0; i < count; i++) {
                VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&point, &clip, &params->mesh->centers[i]);
                depth = 0x80000000 - (int)(point.w * 65536.0f);
                Add__t10ApeTBinMap2ZiZiRCii(&self->fxOrder, &depth, i);
            }
            Sort__t10ApeTBinMap2ZiZi(&self->fxOrder);
            for (k = 0; k < count; k++) {
                fx[n].order[k] = MapValue(&self->fxOrder, k);
            }
            ClearMap(&self->fxOrder);
            self->nFX[self->fxFrame]++;
            return &fx[n];
        }
    }
    return 0;
}
