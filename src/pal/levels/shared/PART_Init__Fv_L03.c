/* PART_Init__Fv -- 3836 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives every particle texture its handle: the icon textures come first, so the
 * handles start right after them. Then come the update routines of the three
 * generic particle kinds of the file: cards that face the camera, and two kinds of
 * streaks stretched between two points. Each particle has its own update function,
 * which clears g_part_updatingPar when the particle has to be removed.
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
    DrawVert vert[0x1400];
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

/* The view of the frame: the projection matrix, then the eye and the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x30];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x4C];
    float depthScale;                       /* 0xC8 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct CardParticle {
    void (*update)(struct CardParticle *self); /* 0x00 */
    unsigned char hidden;                   /* 0x04 */
    short depthOffset;                      /* 0x06 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    float sinA;                             /* 0x1C */
    float cosA;                             /* 0x20 */
    int user[18];                           /* 0x24 */
} CardParticle;

typedef struct StreakParticle {
    void (*update)(struct StreakParticle *self); /* 0x00 */
    unsigned char flipped;                  /* 0x04 */
    unsigned char hidden;                   /* 0x05 */
    unsigned char texU;                     /* 0x06 */
    unsigned char texRepeat;                /* 0x07 */
    unsigned int startColor;                /* 0x08 */
    VEC3 start;                             /* 0x0C */
    float startWidth;                       /* 0x18 */
    unsigned int endColor;                  /* 0x1C */
    VEC3 end;                               /* 0x20 */
    float endWidth;                         /* 0x2C */
    int user[16];                           /* 0x30 */
} StreakParticle;

/* The three vertex formats of the streams. */
typedef struct CardVertex {
    float x, y, z, w;
} CardVertex;

typedef struct PackedVertex {
    unsigned int uv;                        /* 0x00: u in the low half, v in the high half */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} PackedVertex;

typedef struct FloatVertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    float x, y, z;                          /* 0x0C */
} FloatVertex;

extern int _14DrawObjManager$s_numOfIconTxt;
extern int g_ParticleTextureHandles[];
extern int g_ParticleTextureHandlesInternal[];

/* The particle being updated; its update function clears it to remove the particle. */
typedef struct UpdatingParticle {
    void *particle;                         /* 0x00 */
} UpdatingParticle;

extern UpdatingParticle g_part_updatingPar;
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render,
    const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA,
    int unused, float u0, float u1, float v0, float v1);

/* The particle draws may drop objects when the frame has no room left. */
static __inline__ void BeginDrops(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

/* Projects a rotated card on the screen and gives its depth; jumps to the label when the card is behind the camera or
 * off the screen. */
#define PROJECT_CARD(px, py, pz, cosA, sinA, size, depth, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float z = px * m02 + py * m12 + pz * m22 + m32; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, screenZ, halfW, halfH, nearX, nearY, sinH, cosH; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        screenZ = z * inv; \
        depth = (int)(depthScale + screenZ); \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - fabsf(cosA * halfW) - fabsf(sinA * halfW); \
        sinH = sinA * halfH; \
        cosH = cosA * halfH; \
        nearY = fabsf(screenY) - fabsf(sinH) - fabsf(cosH); \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

/* Takes the color of a card; jumps to the label when the stream has no room left for its two triangles. */
#define BEGIN_CARD(card, color, room, hidden) \
    do { \
        color = (card)->color; \
        if ((room) < 6) \
            goto hidden; \
    } while (0)

static __inline__ const int *MinInt(const int *a, const int *b)
{
    return *b < *a ? b : a;
}

static __inline__ const int *MaxInt(const int *a, const int *b)
{
    return *a < *b ? b : a;
}

static __inline__ int ClampInt(int value, int low, int high)
{
    return *MinInt(MaxInt(&value, &low), &high);
}

/* One vertex of a streak, in each of the two formats. */
#define PUT_PACKED_VERTEX(vert, uv, color, corner) \
    do { \
        SetPackedVertex(vert, uv, color, corner##x, corner##y, corner##z); \
    } while (0)

#define PUT_FLOAT_VERTEX(vert, u, v, color, corner) \
    do { \
        SetFloatVertex(vert, u, v, color, corner##x, corner##y, corner##z); \
    } while (0)

/* Writes a streak as a strip of two triangles; the first and the last corners are doubled to cut the strip. */
#define WRITE_PACKED_STREAK(verts, uvStart, uvStartLow, uvEnd, uvEndLow, startColor, endColor) \
    do { \
        PUT_PACKED_VERTEX(&verts[0], uvStart, startColor, a0); \
        PUT_PACKED_VERTEX(&verts[1], uvStart, startColor, a0); \
        PUT_PACKED_VERTEX(&verts[2], uvStartLow, startColor, a1); \
        PUT_PACKED_VERTEX(&verts[3], uvEnd, endColor, b0); \
        PUT_PACKED_VERTEX(&verts[4], uvEndLow, endColor, b1); \
        PUT_PACKED_VERTEX(&verts[5], uvEndLow, endColor, b1); \
    } while (0)

#define WRITE_FLOAT_STREAK(verts, uStart, uEnd, startColor, endColor) \
    do { \
        PUT_FLOAT_VERTEX(&verts[0], uStart, 0.0f, startColor, a0); \
        PUT_FLOAT_VERTEX(&verts[1], uStart, 0.0f, startColor, a0); \
        PUT_FLOAT_VERTEX(&verts[2], uStart, 1.0f, startColor, a1); \
        PUT_FLOAT_VERTEX(&verts[3], uEnd, 0.0f, endColor, b0); \
        PUT_FLOAT_VERTEX(&verts[4], uEnd, 1.0f, endColor, b1); \
        PUT_FLOAT_VERTEX(&verts[5], uEnd, 1.0f, endColor, b1); \
    } while (0)

static __inline__ void SetPackedVertex(PackedVertex *vert, unsigned int uv, unsigned int color, float x, float y, float z)
{
    vert->uv = uv;
    vert->color = color;
    vert->x = x;
    vert->y = y;
    vert->z = z;
}

static __inline__ void SetFloatVertex(FloatVertex *vert, float u, float v, unsigned int color, float x, float y, float z)
{
    vert->u = u;
    vert->v = v;
    vert->color = color;
    vert->x = x;
    vert->y = y;
    vert->z = z;
}

void PART_Init__Fv(void)
{
    int handle = _14DrawObjManager$s_numOfIconTxt;
    unsigned int i;

    for (i = 0; i < 330; i++) {
        g_ParticleTextureHandles[i] = handle;
        g_ParticleTextureHandlesInternal[i] = handle;
        handle++;
    }
}

/* Updates and draws the card particles. */
static int func_L03_061380(CardVertex *verts, int maxVerts, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    CardVertex *vertsEnd = verts + maxVerts;
    const DRAW_RenderContext *view = context->render;
    unsigned int height = context->height;
    unsigned int width = context->width;
    float depthScale = view->depthScale;
    float limitX = view->limitX;
    float limitY = view->limitY;
    float scaleX = view->scaleX;
    float scaleY = view->scaleY;
    float m00 = view->m[0][0], m01 = view->m[0][1], m02 = view->m[0][2], m03 = view->m[0][3];
    float m10 = view->m[1][0], m11 = view->m[1][1], m12 = view->m[1][2], m13 = view->m[1][3];
    float m20 = view->m[2][0], m21 = view->m[2][1], m22 = view->m[2][2], m23 = view->m[2][3];
    float m30 = view->m[3][0], m31 = view->m[3][1], m32 = view->m[3][2], m33 = view->m[3][3];
    PAR_Group *block;
    PAR_Group *next;

    for (block = group->next, next = block->next; block != group; block = next, next = block->next) {
        CardParticle *p = (CardParticle *)block->data + block->first;
        CardParticle *end = p + block->count;

        do {
            if (p->update != 0) {
                g_part_updatingPar.particle = p;
                p->update(p);
                if (g_part_updatingPar.particle == 0) {
                    *p = *--end;
                    continue;
                }
            }
            if (!p->hidden) {
                float px = p->pos.x;
                float py = p->pos.y;
                float pz = p->pos.z;
                float cosA = p->cosA;
                float sinA = p->sinA;
                float size = p->size;
                int depth;
                unsigned int color;
                VEC3 pos;

                PROJECT_CARD(px, py, pz, cosA, sinA, size, depth, skip);
                depth = ClampInt(depth + p->depthOffset, 0, 0xFFFF);
                BEGIN_CARD(p, color, vertsEnd - verts, skip);
                pos.x = px;
                pos.y = py;
                pos.z = pz;
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                    PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosA, sinA, 0,
                    0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
                verts += 6;
            }
skip:
            p++;
        } while (p != end);
        block->count = end - ((CardParticle *)block->data + block->first);
    }
    g_part_updatingPar.particle = 0;
    return 0;
}

/* Updates the streaks with packed texture coordinates and writes them as pairs of triangles. */
static int func_L03_0618D0(PackedVertex *start, int maxVerts, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PackedVertex *vertsEnd = start + maxVerts;
    PackedVertex *verts = start;
    PAR_Group *block;
    PAR_Group *next;

    BeginDrops(_14DrawObjManager$s_singletonInstance.instance, 80.0f);
    for (block = group->next, next = block->next; block != group; block = next, next = block->next) {
        StreakParticle *p = (StreakParticle *)block->data + block->first;
        StreakParticle *end = p + block->count;

        do {
            if (p->update != 0) {
                g_part_updatingPar.particle = p;
                p->update(p);
                if (g_part_updatingPar.particle == 0) {
                    *p = *--end;
                    continue;
                }
            }
            if (!p->hidden) {
                const DRAW_RenderContext *view = context->render;
                float ax = p->start.x;
                float ay = p->start.y;
                float az = p->start.z;
                float bx = p->end.x;
                float by = p->end.y;
                float bz = p->end.z;
                float dx = bx - ax;
                float dy = by - ay;
                float dz = bz - az;
                float ex = view->eye.x - ax;
                float ey = view->eye.y - ay;
                float ez = view->eye.z - az;
                /* The width goes across both the streak and the line of sight. */
                float nx = dy * ez - dz * ey;
                float ny = dz * ex - dx * ez;
                float nz = dx * ey - dy * ex;
                float lengthSq = nx * nx + ny * ny + nz * nz;
                float sideX, sideY, sideZ, s0x, s0y, s0z, s1x, s1y, s1z;
                float a0x, a0y, a0z, a1x, a1y, a1z, b0x, b0y, b0z, b1x, b1y, b1z;
                unsigned int startColor, endColor;
                unsigned int uvStart, uvEnd, uvStartLow, uvEndLow;
                int room;

                if (lengthSq < 9.99999905e-9f) {
                    sideX = 0.0f;
                    sideY = 1.0f;
                    sideZ = 0.0f;
                } else {
                    float inv = 1.0f / sqrtf(lengthSq);

                    sideX = nx * inv;
                    sideY = ny * inv;
                    sideZ = nz * inv;
                }
                s0x = sideX * p->startWidth;
                s0y = sideY * p->startWidth;
                s0z = sideZ * p->startWidth;
                s1x = sideX * p->endWidth;
                s1y = sideY * p->endWidth;
                s1z = sideZ * p->endWidth;
                a0x = ax + s0x;
                a0y = ay + s0y;
                a0z = az + s0z;
                a1x = ax - s0x;
                a1y = ay - s0y;
                a1z = az - s0z;
                b0x = bx + s1x;
                b0y = by + s1y;
                b0z = bz + s1z;
                b1x = bx - s1x;
                b1y = by - s1y;
                b1z = bz - s1z;
                uvEnd = p->texU << 7;
                uvStart = uvEnd;
                if (p->flipped) {
                    uvStart += 0x8000;
                } else {
                    uvEnd += 0x8000;
                }
                uvStartLow = uvStart | 0x80000000;
                startColor = p->startColor;
                uvEndLow = uvEnd | 0x80000000;
                endColor = p->endColor;
                room = vertsEnd - verts;
                if (room >= 6) {
                    WRITE_PACKED_STREAK(verts, uvStart, uvStartLow, uvEnd, uvEndLow, startColor, endColor);
                    verts += 6;
                }
            }
            p++;
        } while (p != end);
        block->count = end - ((StreakParticle *)block->data + block->first);
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    g_part_updatingPar.particle = 0;
    return verts - start;
}

/* Updates the streaks with float texture coordinates and writes them as pairs of triangles. */
static int func_L03_061D80(FloatVertex *start, int maxVerts, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    FloatVertex *vertsEnd = start + maxVerts;
    FloatVertex *verts = start;
    PAR_Group *block;
    PAR_Group *next;

    for (block = group->next, next = block->next; block != group; block = next, next = block->next) {
        StreakParticle *p = (StreakParticle *)block->data + block->first;
        StreakParticle *end = p + block->count;

        do {
            if (p->update != 0) {
                g_part_updatingPar.particle = p;
                p->update(p);
                if (g_part_updatingPar.particle == 0) {
                    *p = *--end;
                    continue;
                }
            }
            if (!p->hidden) {
                const DRAW_RenderContext *view = context->render;
                float ax = p->start.x;
                float ay = p->start.y;
                float az = p->start.z;
                float bx = p->end.x;
                float by = p->end.y;
                float bz = p->end.z;
                float dx = bx - ax;
                float dy = by - ay;
                float dz = bz - az;
                float ex = view->eye.x - ax;
                float ey = view->eye.y - ay;
                float ez = view->eye.z - az;
                /* The width goes across both the streak and the line of sight. */
                float nx = dy * ez - dz * ey;
                float ny = dz * ex - dx * ez;
                float nz = dx * ey - dy * ex;
                float lengthSq = nx * nx + ny * ny + nz * nz;
                float sideX, sideY, sideZ, s0x, s0y, s0z, s1x, s1y, s1z;
                float a0x, a0y, a0z, a1x, a1y, a1z, b0x, b0y, b0z, b1x, b1y, b1z;
                unsigned int startColor, endColor;
                float uStart, uEnd, repeat;

                if (lengthSq < 9.99999905e-9f) {
                    sideX = 0.0f;
                    sideY = 1.0f;
                    sideZ = 0.0f;
                } else {
                    float inv = 1.0f / sqrtf(lengthSq);

                    sideX = nx * inv;
                    sideY = ny * inv;
                    sideZ = nz * inv;
                }
                s0x = sideX * p->startWidth;
                s0y = sideY * p->startWidth;
                s0z = sideZ * p->startWidth;
                s1x = sideX * p->endWidth;
                s1y = sideY * p->endWidth;
                s1z = sideZ * p->endWidth;
                a0x = ax + s0x;
                a0y = ay + s0y;
                a0z = az + s0z;
                a1x = ax - s0x;
                a1y = ay - s0y;
                a1z = az - s0z;
                b0x = bx + s1x;
                b0y = by + s1y;
                b0z = bz + s1z;
                b1x = bx - s1x;
                b1y = by - s1y;
                b1z = bz - s1z;
                if (p->texRepeat != 0) {
                    repeat = p->texRepeat;
                } else {
                    repeat = 1.0f;
                }
                uEnd = p->texU * repeat * (1.0f / 256.0f);
                uStart = uEnd;
                if (p->flipped) {
                    uStart = uEnd + repeat;
                } else {
                    uEnd = uEnd + repeat;
                }
                startColor = p->startColor;
                endColor = p->endColor;
                if (vertsEnd - verts >= 6) {
                    WRITE_FLOAT_STREAK(verts, uStart, uEnd, startColor, endColor);
                    verts += 6;
                }
            }
            p++;
        } while (p != end);
        block->count = end - ((StreakParticle *)block->data + block->first);
    }
    g_part_updatingPar.particle = 0;
    return verts - start;
}
