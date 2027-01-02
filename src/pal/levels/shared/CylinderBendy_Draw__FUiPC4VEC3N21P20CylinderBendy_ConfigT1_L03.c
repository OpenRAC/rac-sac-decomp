/* CylinderBendy_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1 -- 5144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the side of a cylinder that is pulled out of its straight direction. The pull is
 * a vector whose length, multiplied by the stiffness and reduced by the rest length,
 * gives the bend, up to a maximum; a pull that is too short does not bend anything. Ring
 * after ring the axis turns further towards the opposite side of the pull, by one step of
 * the bend for each ring. The whole side is one triangle strip that takes the pairs of
 * rings one after the other. The radius is blended from the start value towards the end
 * value; the steps are counted for one segment more than there are, so the last ring
 * stops one step before the end radius and the full length. The texture is a disc: the
 * offset from its centre grows with the square of the progress along the cylinder. From
 * the first fading ring on, the alpha of the colour runs out towards the last ring. After
 * the drawing the turn angle and the texture scroll of the configuration advance and
 * wrap, and the centre of the last ring is stored in it. Nothing is drawn with fewer than
 * 3 or more than 32 sides, or without rings. As in the retail code, every point of a ring
 * is written twice: first with its part along one of the two directions across the axis,
 * then with both parts.
 *
 * The second function belongs to the particle system that follows: it moves the chips of
 * a group, lets them bounce on the ground, and draws the ones that are on screen. As in
 * the retail code, it also writes the two corners of every card it draws to the start of
 * the vertex buffer, over those of the card before, and returns that it used no vertices.
 *
 * Adapted from rac-sac-decomp src/levels/shared/BendyLine_SetColor__FP10Line_GroupUi_L14.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y; } AVec2;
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
    int fontTex[0xD7];
    AglTexture *mapHidden;
    AglTexture *mapReveal;
    unsigned char levelLoaded;
    unsigned char b69, b6A, b6B;
    int w6C;
    int w70;
    unsigned char b74;
    int w78;
    int w7C;
    unsigned char b80, b81, b82;
    APERGBA hackColor;
    unsigned char useHackColor;
    unsigned char useHackMaterial;
    unsigned char hackLayer;
    unsigned char useHackLayer;
    unsigned char vignette;
    Scissor scissor[8];
    unsigned char scissorOn;
    unsigned char nScissor;
    unsigned short nScissored;
    StreamTxt stream[2];
    StreamTable streamTable[2];
    int wF0;
    AglTexture *hackInst[4];
    int hackMode;
    unsigned char dropObjs;
    float dropRate;
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[3][4];                       /* 0x40 */
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    VEC3 front;                             /* 0xC0 */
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

typedef struct CylinderBendy_Config {
    float startRadius;              /* 0x00 */
    float endRadius;                /* 0x04 */
    float length;                   /* 0x08 */
    unsigned int segments;          /* 0x0C: rings along the cylinder */
    float spinSpeed;                /* 0x10 */
    float spin;                     /* 0x14: angle of the first side */
    int scrollSpeed;                /* 0x18 */
    int scroll;                     /* 0x1C */
    unsigned int sides;             /* 0x20 */
    float stiffness;                /* 0x24 */
    float maxBend;                  /* 0x28 */
    float restLength;               /* 0x2C */
    unsigned int fadeStart;         /* 0x30: first ring that fades */
    unsigned int color;             /* 0x34 */
    VEC3 end;                       /* 0x38: centre of the last ring */
} CylinderBendy_Config;

struct ExtMaterial;

typedef struct CylinderVertex {
    unsigned int uv;                /* 0x00: u in the low half, v in the high half */
    unsigned int color;             /* 0x04 */
    VEC3 pos;                       /* 0x08 */
} CylinderVertex;

typedef struct Bool {
    unsigned char value;
} Bool;

extern const VEC3 g_zeroVec3;

extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int type);
extern char *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const struct ExtMaterial *ext);
extern float sqrtf(float x);
extern float cosf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Leaves the output alone when the vector is too short. */
static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.5367432e-07f)) {
        float inverse = 1.0f / sqrtf(lengthSquared);

        out->x = v->x * inverse;
        out->y = v->y * inverse;
        out->z = v->z * inverse;
    }
}

/* The same, and returns the length the vector had, or zero when it is too short. */
static __inline__ float NormalizeLength(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (lengthSquared < 9.5367432e-07f)
        return 0.0f;
    length = sqrtf(lengthSquared);
    inverse = 1.0f / length;
    out->x = v->x * inverse;
    out->y = v->y * inverse;
    out->z = v->z * inverse;
    return length;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void AddScaledTo(VEC3 *v, const VEC3 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static __inline__ Bool IsNearZero(float x)
{
    Bool result;

    result.value = __builtin_fabsf(x) <= 0.00001f;
    return result;
}

/* The sine and the cosine of an angle of -pi .. pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

/* Brings a value that left a cyclic range back in at the other end; returns the new value. */
static __inline__ float WrapFloat(float *value, float low, float high)
{
    float x = *value;

    if (x < low)
        x = *value = high - (low - x);
    else if (x > high)
        x = *value = low + (x - high);
    return x;
}

static __inline__ int WrapInt(int *value, int low, int high)
{
    int x = *value;

    if (x < low) {
        x = high - (low - x);
        *value = x;
    } else if (x > high) {
        x = low + (x - high);
        *value = x;
    }
    return x;
}

/* Turns an offset from the centre of the texture, -0.5 .. 0.5, into a packed coordinate. */
static __inline__ unsigned int PackTexel(float x)
{
    return (unsigned int)((x + 0.5f) * 30583.0f);
}

void CylinderBendy_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1(unsigned int material, const VEC3 *start, const VEC3 *pull, const VEC3 *dir, CylinderBendy_Config *config, const VEC3 *reference)
{
    VEC3 ring[32 + 1];              /* the points of the previous ring */
    float cosines[32 + 1];
    float sines[32 + 1];
    VEC3 side, up, bend, pullDir, current;
    unsigned int count;
    CylinderVertex *vertices;
    float lowest, highest;
    float uStep, vStep, angleStep, segmentLength, angle, pullLength, amount, fadeStep;
    unsigned int corner, row, column;

#define PUT_VERTEX(VERTEX, UV, COLOR, POINT) \
    do { \
        CylinderVertex *out = (VERTEX); \
        out->uv = (UV); \
        out->color = (COLOR); \
        out->pos.x = (POINT).x; \
        out->pos.y = (POINT).y; \
        out->pos.z = (POINT).z; \
    } while (0)

    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 6), 0);
    if (config->sides < 3 || config->sides > 32)
        return;
    if (config->segments == 0)
        return;
    count = config->sides * 2 + 2;
    vertices = (CylinderVertex *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(count * config->segments, material, 0);
    if (vertices == 0)
        return;
    uStep = 1.0f / (float)(config->sides + 1);
    vStep = 1.0f / (float)(config->segments + 1);
    angleStep = uStep * (2.0f * 3.1415927f);
    segmentLength = config->length * vStep;
    angle = config->spin;
    Cross(&side, reference, dir);
    Normalize(&side, &side);
    Cross(&up, dir, &side);
    Copy(&bend, &g_zeroVec3);
    Copy(&pullDir, pull);
    pullLength = NormalizeLength(&pullDir, &pullDir);
    amount = pullLength * config->stiffness - config->restLength;
    if (!IsNearZero(pullLength).value && amount > 0.0f) {
        if (config->maxBend < amount)
            amount = config->maxBend;
        AddScaledTo(&bend, &pullDir, -amount * vStep);
    }
    lowest = -3.1415927f;
    highest = 3.1415927f;
    Copy(&current, start);
    for (corner = 0; corner <= config->sides; corner++) {
        if (angle < lowest)
            angle = highest - (lowest - angle);
        else if (angle > highest)
            angle = lowest + (angle - highest);
        SinCos(angle, &sines[corner], &cosines[corner]);
        angle += angleStep;
        AddScaled(&ring[corner], &current, &side, cosines[corner] * config->startRadius);
        AddScaledTo(&ring[corner], &up, sines[corner] * config->startRadius);
    }
    fadeStep = 1.0f / ((float)(config->segments - config->fadeStart) + 1.0f);
    for (row = 1; row <= config->segments; row++) {
        float farOffset = (float)row * vStep;
        float nearOffset = (float)(row - 1) * vStep;
        float radius = (config->endRadius - config->startRadius) * farOffset + config->startRadius;
        VEC3 forward, left, normal, next;

        AddScaled(&forward, dir, &bend, (float)row);
        Normalize(&forward, &forward);
        Cross(&left, &up, &forward);
        Normalize(&left, &left);
        Cross(&normal, &forward, &left);
        AddScaled(&next, &current, &forward, segmentLength);
        farOffset *= farOffset;
        nearOffset *= nearOffset;
        for (column = 0; column <= config->sides; column++) {
            VEC3 point;
            unsigned int opposite = config->sides - column;

            AddScaled(&point, &next, &left, cosines[column] * radius);
            AddScaledTo(&point, &normal, sines[column] * radius);
            {
                unsigned int nearUV, farUV, nearColor, farColor;
                float sine, cosine;
                unsigned int u, alpha;

                sine = sines[opposite];
                u = PackTexel(nearOffset * 0.5f * sine);
                cosine = cosines[opposite];
                nearUV = u | (PackTexel(nearOffset * 0.5f * cosine) << 16);
                u = PackTexel(farOffset * 0.5f * sine);
                farUV = u | (PackTexel(farOffset * 0.5f * cosine) << 16);
                nearColor = farColor = config->color;
                alpha = config->color >> 24;
                if (row >= config->fadeStart) {
                    unsigned int nearAlpha = (unsigned int)((float)(config->segments - row + 1) * fadeStep * (float)alpha);
                    unsigned int farAlpha = (unsigned int)((float)(config->segments - row) * fadeStep * (float)alpha);

                    nearColor = (config->color & 0xFFFFFF) | (nearAlpha << 24);
                    farColor = (config->color & 0xFFFFFF) | (farAlpha << 24);
                }
                PUT_VERTEX(&vertices[column * 2], nearUV, nearColor, ring[column]);
                PUT_VERTEX(&vertices[column * 2 + 1], farUV, farColor, point);
            }
            Copy(&ring[column], &point);
        }
        vertices += count;
        Copy(&current, &next);
    }
    config->spin += config->spinSpeed;
    WrapFloat(&config->spin, -3.1415927f, 3.1415927f);
    config->scroll += config->scrollSpeed;
    WrapInt(&config->scroll, 0, 0xF0000);
    Copy(&config->end, &current);
}

extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern struct DRAW_Card *DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

/* Loads the screen center, the culling limits and the projection of a view. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]


/* Lets the manager drop some of the draw objects while a system is drawn. */
static __inline__ void StartDropping(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void StopDropping(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

/* The mirror images of a sprite. */
typedef enum ChipMirror { CHIP_PLAIN, CHIP_FLIPPED_Y, CHIP_FLIPPED_BOTH, CHIP_FLIPPED_X } ChipMirror;

typedef struct ChipParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float groundY;                          /* 0x20 */
    float gravity;                          /* 0x24 */
    float bounce;                           /* 0x28 */
    float friction;                         /* 0x2C */
    unsigned int firstTexel;                /* 0x30: two halves, in texels */
    unsigned int lastTexel;                 /* 0x34 */
    unsigned short mirror;                  /* 0x38 */
    unsigned short bounces;                 /* 0x3A */
} ChipParticle;

/* The two halves of a texel position. */
#define TEXEL_U(texel) ((texel) & 0xFFFF)
#define TEXEL_V(texel) (((texel) >> 16) & 0xFFFF)

/* Projects a square card: its corners and depth on the screen, or a jump when it is behind the camera or off screen. */
#define PROJECT_CARD(px, py, pz, half, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float z = px * m02 + py * m12 + pz * m22 + m32; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY; \
\
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = half * inv; \
        relX = x * inv; \
        relY = y * inv; \
        relZ = z * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        screenX = centerX + relX; \
        screenY = centerY + relY; \
        x0 = (int)(screenX - halfW); \
        y0 = (int)(screenY - halfH); \
        x1 = (int)(screenX + halfW); \
        y1 = (int)(screenY + halfH); \
        depth = (int)(centerZ + relZ); \
        nearX = fabsf(relX) - halfW; \
        nearY = fabsf(relY) - halfH; \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

static __inline__ void SetFirstCard(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    v->uv = uv;
    v->x = x;
    v->y = y;
    v->z = z;
    v->color = color;
}

static __inline__ void SetLastCard(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        v->uv = uv;
        v->x = x;
        v->y = y;
        v->z = z;
        v->color = color;
    } while (0);
}

static __inline__ void SetCard(SpriteVertex *v, unsigned int color, unsigned int firstUv, int x0, int y0, unsigned int lastUv, int x1, int y1, int z)
{
    do {
        SetFirstCard(&v[0], firstUv, color, x0, y0, z);
        SetLastCard(&v[1], lastUv, color, x1, y1, z);
    } while (0);
}

/* Moves, bounces and draws the chips of a group for a frame, and frees the dead ones. */
static int func_L03_1640A0(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    StartDropping(_14DrawObjManager$s_singletonInstance.instance, 75.0f);
    view = context->render;
    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        ChipParticle *first = (ChipParticle *)node->data + node->first;
        ChipParticle *end = first + node->count;
        ChipParticle *p = first;

        do {
            float velY = p->velocity.y - p->gravity;
            float velX = p->velocity.x;
            float velZ = p->velocity.z;
            float half = p->size;
            float groundY = p->groundY;
            float px = p->pos.x + velX;
            float py = p->pos.y + velY;
            float pz = p->pos.z + velZ;
            int x0, y0, x1, y1, depth;
            VEC3 pos;

            if (py < groundY) {
                if (p->bounces) {
                    p->bounces--;
                    velX *= p->friction;
                    p->velocity.x = velX;
                    velY *= -p->bounce;
                    py = groundY + groundY - py;
                    velZ *= p->friction;
                    p->velocity.z = velZ;
                } else if (py + half < groundY) {
                    if (p == first) {
                        first++;
                        goto next;
                    }
                    *p = *--end;
                    continue;
                }
            }
            p->velocity.y = velY;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            PROJECT_CARD(px, py, pz, half, next);
            {
                unsigned int color = p->color;
                unsigned int firstTexel = p->firstTexel;
                unsigned int lastTexel = p->lastTexel;

                if (p->mirror == CHIP_PLAIN) {
                    SetCard(vertices, color, firstTexel, x0, y0, lastTexel, x1, y1, depth);
                } else if (p->mirror == CHIP_FLIPPED_Y) {
                    SetCard(vertices, color, firstTexel, x0, y1, lastTexel, x1, y0, depth);
                } else if (p->mirror == CHIP_FLIPPED_BOTH) {
                    SetCard(vertices, color, firstTexel, x1, y1, lastTexel, x0, y0, depth);
                } else {
                    SetCard(vertices, color, firstTexel, x1, y0, lastTexel, x0, y1, depth);
                }
                pos.x = px;
                pos.y = py;
                pos.z = pz;
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    half, half, color, 0,
                    (float)TEXEL_U(firstTexel) / (float)context->width, (float)TEXEL_U(lastTexel) / (float)context->width, (float)TEXEL_V(firstTexel) / (float)context->height, (float)TEXEL_V(lastTexel) / (float)context->height);
            }
next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (ChipParticle *)node->data;
    }
    StopDropping(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
