/* Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams -- 740 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes the next 3D draw object, unless objects are being dropped at random or
 * its bounding sphere is outside the view frustum, and reserves its vertices when
 * asked to; returns null when the pool is full.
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
    short nVerts;                           /* 0x14 */
    short pad_16;
    AMtx *mtx;                              /* 0x18 */
    unsigned char scissor;                  /* 0x1C */
    unsigned char layer;                    /* 0x1D */
    unsigned char prim;                     /* 0x1E */
    unsigned char format;                   /* 0x1F */
    struct {
        unsigned int colored : 1;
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
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x1800];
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

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *mgr, int *index, const void *params);

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef struct DrawObj3DCreateParams {
    unsigned int nVerts;                    /* 0x00 */
    const VEC3 *center;                     /* 0x04 */
    float radius;                           /* 0x08 */
} DrawObj3DCreateParams;

extern const AVec3 _10AVec3Const$ZERO;
extern const AVec2 _10AVec2Const$ZERO;
extern const APERGBA _12ApeRGBAConst$WHITE;
extern void Reset__7DrawObj(DrawObj *self);
extern DrawVert *AllocateNVert__14DrawObjManagerib(DrawObjManager *self, int count, int usePool);
extern DrawVert *GetVert__C7DrawObji(const DrawObj *self, int i);

static __inline__ void SetUV(AVec2 *self, const AVec2 *other)
{
    self->x = other->x;
    self->y = other->y;
}

static __inline__ void SetPos(AVec3 *self, const AVec3 *other)
{
    self->q = other->q;
}

static __inline__ void InitVert(DrawVert *self)
{
    SetPos(&self->pos, &_10AVec3Const$ZERO);
    SetUV(&self->uv, &_10AVec2Const$ZERO);
    self->color = _12ApeRGBAConst$WHITE;
}

static __inline__ void CopyVert(DrawVert *self, const DrawVert *other)
{
    SetPos(&self->pos, &other->pos);
    SetUV(&self->uv, &other->uv);
    self->color = other->color;
}

static __inline__ void PutBlank(DrawVert *vert)
{
    DrawVert blank;
    DrawVert *source = &blank;

    InitVert(source);
    CopyVert(vert, source);
}

static __inline__ DrawVert *AllocateVerts(DrawObj *obj, int count)
{
    DrawVert *verts = AllocateNVert__14DrawObjManagerib(_14DrawObjManager$s_singletonInstance.instance, count, obj->flags.is2D);
    int i;

    if (obj->verts == 0) {
        obj->verts = verts;
    }
    if (verts != 0) {
        obj->nVerts = count;
        for (i = 0; i < count; i++) {
            PutBlank(GetVert__C7DrawObji(obj, i));
        }
    }
    return verts;
}

typedef struct Sphere { VEC3 center; float radius; } Sphere;
typedef struct Plane { float x, y, z, w; } Plane;

typedef struct RenderTarget {
    char pad_00[0x80];
    Plane planes[6];                        /* 0x80 */
} RenderTarget;

typedef struct McpGlobals {
    char pad_00[0x1C094];
    RenderTarget *target;                   /* 0x1C094 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

static __inline__ unsigned char SphereVisible(const RenderTarget *target, const Sphere *sphere)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        const Plane *plane = &target->planes[i];

        if (EeDot3(plane->x, plane->y, plane->z, sphere->center.x, sphere->center.y, sphere->center.z) + plane->w + sphere->radius < 0.0f) {
            return 0;
        }
    }
    return 1;
}

static __inline__ void SetSphere(Sphere *sphere, const VEC3 *center, float radius)
{
    float x = center->x;
    float y = center->y;
    float z = center->z;

    sphere->center.x = x;
    sphere->center.y = y;
    sphere->center.z = z;
    sphere->radius = radius;
}

static __inline__ unsigned char PointVisible(const RenderTarget *target, const VEC3 *center, float radius)
{
    Sphere sphere;

    SetSphere(&sphere, center, radius);
    return SphereVisible(target, &sphere);
}

extern char g_apeRandom[];
extern float GetFloat32__9ApeRandomff(void *self, float low, float high);

DrawObj *Allocate3DDrawObj__14DrawObjManagerRiPC21DrawObj3DCreateParams(DrawObjManager *self, int *index, const void *params)
{
    const DrawObj3DCreateParams *create = params;

    if (self->dropObjs && GetFloat32__9ApeRandomff(g_apeRandom, 0.0f, 100.0f) > self->dropRate) {
        return 0;
    }
    if (self->n3D < 0x200) {
        if (create != 0 && create->center != 0
            && !PointVisible(g_pMcpGlobals->target, create->center, create->radius)) {
            return 0;
        }
        *index = self->n3D;
        Reset__7DrawObj(&self->obj3D[*index]);
        self->obj3D[*index].material = self->defMaterial;
        if (create != 0) {
            unsigned int count = create->nVerts;

            if (count < 2) {
                return 0;
            }
            if (AllocateVerts(&self->obj3D[*index], count) == 0) {
                return 0;
            }
        }
        self->n3D++;
        return &self->obj3D[*index];
    }
    return 0;
}
