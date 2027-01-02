/* EmitParticles__FG13DRIPPYFIRE_IDPC22DRIPPYFIRE_ConeEmitterPfff -- 4792 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the drops and the splashes of a dripping fire inside a cone, and
 * updates and draws the neighbouring group of rotating cards.
 */

typedef struct { unsigned char c[4]; } APERGBA;
/* The coordinates can also be read as an array. */
typedef struct {
    union {
        struct { float x, y, z; } s;
        float v[3];
    } u;
} VEC3;
typedef struct { float x, y, z, w; } VEC4;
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
    DrawObj obj3D[0x109];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap materials;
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

/* Particle emitters and particle group renderers. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10, in the group header only */
} PAR_Block;

typedef struct ViewInfo {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x30];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    char pad_C8[4];
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} ViewInfo;

typedef struct PAR_DrawContext {
    ViewInfo *view;                         /* 0x00 */
    unsigned short tilesX;                  /* 0x04 */
    unsigned short tilesY;                  /* 0x06 */
} PAR_DrawContext;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float cosine, float sine, int flags,
    float u0, float u1, float v0, float v1);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void VEC_ScaleTo(VEC4 *dst, const VEC3 *src, float scale)
{
    dst->x = scale * src->u.s.x;
    dst->y = scale * src->u.s.y;
    dst->z = scale * src->u.s.z;
}

static __inline__ void VEC_AddTo(VEC4 *dst, const VEC3 *a, const VEC4 *b)
{
    dst->x = a->u.s.x + b->x;
    dst->y = a->u.s.y + b->y;
    dst->z = a->u.s.z + b->z;
}

/* Lets the draw object pool drop part of the objects while particles are drawn. */
static __inline__ void BeginDrop(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

/* The two particle systems of one effect. */
typedef struct DRIPPYFIRE_ID {
    int drops;
    int splashes;
} DRIPPYFIRE_ID;

typedef struct DRIPPYFIRE_Config {
    float growth;                           /* 0x00 */
    float life0, life1;                     /* 0x04 */
    float speed0, speed1;                   /* 0x0C */
    float gravity;                          /* 0x14 */
    float spin;                             /* 0x18 */
    unsigned int dropColor;                 /* 0x1C */
    unsigned int splashColor;               /* 0x20 */
    float scale0, scale1;                   /* 0x24 */
    unsigned char scaleBoth;                /* 0x2C */
} DRIPPYFIRE_Config;

typedef struct DRIPPYFIRE_ConeEmitter {
    MATRIX3 basis;                          /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float cosMin;                           /* 0x30 */
    float radius0, radius1;                 /* 0x34 */
    const DRIPPYFIRE_Config *config;        /* 0x3C */
    VEC3 drift;                             /* 0x40 */
    const MATRIX4 *parent;                  /* 0x4C */
} DRIPPYFIRE_ConeEmitter;

typedef struct FIRE_Particle {
    float floorY;                           /* 0x00 */
    float time;                             /* 0x04 */
    float rate;                             /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    VEC3 vel;                               /* 0x18 */
    unsigned int color;                     /* 0x24 */
    unsigned int alpha;                     /* 0x28 */
    float gravity;                          /* 0x2C */
    float growth;                           /* 0x30 */
    float cosine, sine;                     /* 0x34 */
    float spinCosine, spinSine;             /* 0x3C */
    float scaleX;                           /* 0x44 */
    float scaleY;                           /* 0x48 */
    const MATRIX4 *parent;                  /* 0x4C */
} FIRE_Particle;

typedef struct CARD_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float gravity;                          /* 0x24 */
    float size;                             /* 0x28 */
    float growth;                           /* 0x2C */
    float cosine, sine;                     /* 0x30 */
    float spinCosine, spinSine;             /* 0x38 */
    float alpha;                            /* 0x40 */
    float dragXZ;                           /* 0x44 */
    float dragY;                            /* 0x48 */
    const MATRIX4 *parent;                  /* 0x4C */
} CARD_Particle;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int pad_0C;
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

extern FIRE_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *dst, const MATRIX3 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *dst, const MATRIX4 *m, const VEC3 *v);

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *t, CollSurfaceInfo *info,
    const VEC3 *from, const VEC3 *delta, float length, int mask, int a, int b, unsigned int c);

static __inline__ void VEC_Set(VEC3 *v, float x, float y, float z)
{
    v->u.s.x = x;
    v->u.s.y = y;
    v->u.s.z = z;
}

void EmitParticles__FG13DRIPPYFIRE_IDPC22DRIPPYFIRE_ConeEmitterPfff(DRIPPYFIRE_ID id, const DRIPPYFIRE_ConeEmitter *e,
    float *rates, float age, float step)
{
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float growth = e->config->growth;
    float lifeMin = e->config->life0;
    float lifeRange = (e->config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    float cosMin = e->cosMin;
    float cosRange = (1.0f - cosMin) * 4.656613e-10f;
    float spinMin = -e->config->spin;
    float spinRange = (e->config->spin + e->config->spin) * 4.656613e-10f;
    float scaleMin = e->config->scale0;
    float scaleRange = (e->config->scale1 - scaleMin) * 4.656613e-10f;
    unsigned int dropColor = e->config->dropColor & 0xFFFFFF;
    float dropAlpha = (float)((e->config->dropColor >> 24) & 0xFF) + 0.9f;
    unsigned int splashColor = e->config->splashColor & 0xFFFFFF;
    float splashAlpha = (float)((e->config->splashColor >> 24) & 0xFF) + 0.9f;
    float gravity = e->config->gravity;
    int scaleBoth = e->config->scaleBoth;
    const MATRIX4 *parent = e->parent;
    float centerX = e->center.u.s.x;
    float centerY = e->center.u.s.y;
    float centerZ = e->center.u.s.z;
    float driftX = e->drift.u.s.x;
    float driftY = e->drift.u.s.y;
    float driftZ = e->drift.u.s.z;
    float time = age;
    VEC3 local;
    VEC3 dropAxis;
    int wanted;

    rand();
    wanted = (int)*rates;
    while (wanted > 0) {
        FIRE_Particle *parts;
        FIRE_Particle *p;
        FIRE_Particle *end;
        int count;

        parts = PAR_Emit__FPiii(&count, id.drops, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float lifeRand, speedRand, coneRand, phiRand, spinRand, turnRand, scaleRand;
            float radius, life, speed, cosTheta, sinTheta, phi, spin, turn, scale;
            float x, y, z, velX, velY, velZ;
            float cosPhi, sinPhi, turnCosine, turnSine, spinCosine, spinSine;

            rand();
            rand();
            lifeRand = rand();
            speedRand = rand();
            coneRand = rand();
            phiRand = rand();
            spinRand = rand();
            turnRand = rand();
            scaleRand = rand();
            radius = radiusMin + radiusRange * radiusRand;
            life = lifeMin + lifeRange * lifeRand;
            speed = speedMin + speedRange * speedRand;
            cosTheta = cosMin + cosRange * coneRand;
            phi = phiRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            spin = spinMin + spinRange * spinRand;
            turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            scale = scaleMin + scaleRange * scaleRand;
            cosPhi = cosf(phi);
            sinPhi = SineOf(phi, cosPhi);
            sinTheta = sqrtf(1.0f - cosTheta * cosTheta);
            {
                float rate = 1.0f / life; VEC3 dir = { cosPhi * sinTheta, sinPhi * sinTheta, cosTheta };

                dropAxis = dir;
                local = dropAxis;
                VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, &e->basis, &local);
                turnCosine = cosf(turn);
                turnSine = SineOf(turn, turnCosine);
                p->cosine = turnCosine;
                p->sine = turnSine;
                spinCosine = cosf(spin);
                spinSine = SineOf(spin, spinCosine);
                p->spinSine = spinSine;
                p->spinCosine = spinCosine;
                x = centerX + dir.u.s.x * radius;
                y = centerY + dir.u.s.y * radius;
                z = centerZ + dir.u.s.z * radius;
                velX = dir.u.s.x * speed + driftX;
                velY = dir.u.s.y * speed + driftY;
                velZ = dir.u.s.z * speed + driftZ;
                p->time = 1.0f - time * rate;
                p->rate = rate;
                p->gravity = gravity;
                p->color = dropColor;
                p->alpha = (unsigned int)dropAlpha;
                p->growth = growth;
                p->scaleX = scale;
                p->parent = parent;
                VEC_Set(&p->pos, x, y, z);
                VEC_Set(&p->vel, velX, velY, velZ);
                p->scaleY = scaleBoth ? scale : 1.0f;
                {
                    const VEC3 *pos = &p->pos;
                    float distance;
                    CollSurfaceInfo info;
                    VEC3 delta = { p->vel.u.s.x, -p->gravity * life, p->vel.u.s.z };

                    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, pos,
                            &delta, 50.0f, 0x28, 0, 0, 0)) {
                        VEC4 offset, hit;

                        VEC_ScaleTo(&offset, &delta, distance);
                        VEC_AddTo(&hit, pos, &offset);
                        p->floorY = hit.y;
                    } else {
                        p->floorY = p->pos.u.s.y - 1.0f;
                    }
                }
                time += step;
            }
        }
        wanted -= count;
    }
    wanted = (int)*rates;
    while (wanted > 0) {
        FIRE_Particle *parts;
        FIRE_Particle *p;
        FIRE_Particle *end;
        int count;

        parts = PAR_Emit__FPiii(&count, id.splashes, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float lifeRand, speedRand, coneRand, phiRand, spinRand, turnRand, scaleRand;
            float radius, life, speed, cosTheta, sinTheta, phi, spin, turn, scale;
            float x, y, z, velX, velY, velZ;
            float cosPhi, sinPhi, turnCosine, turnSine, spinCosine, spinSine;

            rand();
            rand();
            lifeRand = rand();
            speedRand = rand();
            coneRand = rand();
            phiRand = rand();
            spinRand = rand();
            turnRand = rand();
            scaleRand = rand();
            radius = radiusMin + radiusRange * radiusRand;
            life = lifeMin + lifeRange * lifeRand;
            speed = speedMin + speedRange * speedRand;
            cosTheta = cosMin + cosRange * coneRand;
            phi = phiRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            spin = spinMin + spinRange * spinRand;
            turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            scale = scaleMin + scaleRange * scaleRand;
            cosPhi = cosf(phi);
            sinPhi = SineOf(phi, cosPhi);
            sinTheta = sqrtf(1.0f - cosTheta * cosTheta);
            {
                VEC3 splashAxis;
                float rate = 1.0f / life; VEC3 dir = { cosPhi * sinTheta, sinPhi * sinTheta, cosTheta };

                splashAxis = dir;
                local = splashAxis;
                VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, &e->basis, &local);
                turnCosine = cosf(turn);
                turnSine = SineOf(turn, turnCosine);
                p->cosine = turnCosine;
                p->sine = turnSine;
                spinCosine = cosf(spin);
                spinSine = SineOf(spin, spinCosine);
                p->spinSine = spinSine;
                p->spinCosine = spinCosine;
                x = centerX + dir.u.s.x * radius;
                y = centerY + dir.u.s.y * radius;
                z = centerZ + dir.u.s.z * radius;
                velX = dir.u.s.x * speed + driftX;
                velY = dir.u.s.y * speed + driftY;
                velZ = dir.u.s.z * speed + driftZ;
                p->time = 1.0f - time * rate;
                p->rate = rate;
                p->gravity = gravity;
                p->color = splashColor;
                p->alpha = (unsigned int)splashAlpha;
                p->growth = growth;
                p->scaleX = scale;
                p->parent = parent;
                VEC_Set(&p->pos, x, y, z);
                VEC_Set(&p->vel, velX, velY, velZ);
                p->scaleY = scaleBoth ? scale : 1.0f;
                {
                    const VEC3 *pos = &p->pos;
                    float distance;
                    CollSurfaceInfo info;
                    VEC3 delta = { p->vel.u.s.x, -p->gravity * life, p->vel.u.s.z };

                    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, pos,
                            &delta, 50.0f, 0x28, 0, 0, 0)) {
                        VEC4 offset, hit;

                        VEC_ScaleTo(&offset, &delta, distance);
                        VEC_AddTo(&hit, pos, &offset);
                        p->floorY = hit.y;
                    } else {
                        p->floorY = p->pos.u.s.y - 1.0f;
                    }
                }
                time += step;
            }
        }
        wanted -= count;
    }
    *rates -= (int)*rates;
}

/* Texture coordinates of the edges of a tile. */
#define TILE_U(context, column) ((float)(column) / (context)->tilesX)
#define TILE_V(context, row) ((float)(row) / (context)->tilesY)

static __inline__ void VEC_Move(VEC3 *v, float x, float y, float z)
{
    v->u.s.x += x;
    v->u.s.y += y;
    v->u.s.z += z;
}

/* Projects a card on the screen; jumps to the label when it is behind the camera or off the screen. */
#define SKIP_HIDDEN_CARD(px, py, pz, cosine, sine, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scale, screenX, screenY, sizeX, sizeY, x0, y0, x1, y1, edgeX, edgeY; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scale = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        sizeX = scaleX * scale; \
        sizeY = scaleY * scale; \
        x0 = cosine * sizeX; \
        y0 = sine * sizeY; \
        x1 = sine * sizeX; \
        y1 = cosine * sizeY; \
        edgeX = fabsf(screenX) - fabsf(x0) - fabsf(x1); \
        edgeY = fabsf(screenY) - fabsf(y0) - fabsf(y1); \
        if (edgeX > limitX || edgeY > limitY) \
            goto hidden; \
    } while (0)

/* Updates the cards of a group and draws those that are on the screen. */
static int DrawFireCards(const void *unused0, int unused1, PAR_Block *group, PAR_DrawContext *context)
{
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    unsigned int tilesX, tilesY;
    ViewInfo *view;
    PAR_Block *block;

    BeginDrop(_14DrawObjManager$s_singletonInstance.instance, 80.0f);
    view = context->view;
    tilesX = context->tilesX;
    tilesY = context->tilesY;
    limitX = view->limitX;
    limitY = view->limitY;
    scaleX = view->scaleX;
    scaleY = view->scaleY;
    m00 = view->m[0][0];
    m01 = view->m[0][1];
    m03 = view->m[0][3];
    m10 = view->m[1][0];
    m11 = view->m[1][1];
    m13 = view->m[1][3];
    m20 = view->m[2][0];
    m21 = view->m[2][1];
    m23 = view->m[2][3];
    m30 = view->m[3][0];
    m31 = view->m[3][1];
    m33 = view->m[3][3];
    for (block = group->next; block != group; block = block->next) {
        CARD_Particle *begin = (CARD_Particle *)block->parts + block->first;
        CARD_Particle *end = begin + block->count;
        CARD_Particle *p = begin;

        do {
            float time, size, cosine, sine;
            float worldX, worldY, worldZ;
            unsigned int color;
            VEC3 pos;

            time = p->time;
            if (time < 0.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                    continue;
                }
                end--;
                *p = *end;
                continue;
            }
            {
                float velX, velY, velZ;
                float drag = p->dragXZ;

                velX = p->vel.u.s.x * drag;
                velZ = p->vel.u.s.z * drag;
                velY = p->vel.u.s.y * p->dragY - p->gravity;
                p->vel.u.s.x = velX;
                p->vel.u.s.z = velZ;
                p->vel.u.s.y = velY;
                p->time = time - p->rate;
                VEC_Move(&p->pos, velX, velY, velZ);
                worldX = p->pos.u.s.x;
                worldY = p->pos.u.s.y;
                worldZ = p->pos.u.s.z;
            }
            if (p->parent != 0) {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, p->parent, &p->pos);
                worldX = pos.u.s.x;
                worldY = pos.u.s.y;
                worldZ = pos.u.s.z;
            }
            {
                float c = p->cosine, s = p->sine, ss = p->spinSine, sc = p->spinCosine;

                cosine = sc * c - ss * s;
                sine = sc * s + ss * c;
            }
            size = p->size + time * p->growth;
            p->sine = sine;
            p->cosine = cosine;
            SKIP_HIDDEN_CARD(worldX, worldY, worldZ, cosine, sine, size, next);
            color = p->color | ((unsigned int)(p->alpha * time) << 24);
            pos.u.s.x = worldX;
            pos.u.s.y = worldY;
            pos.u.s.z = worldZ;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosine, sine, 0,
                TILE_U(context, 0), TILE_U(context, tilesX), TILE_V(context, 0), TILE_V(context, tilesY));
        next:
            p++;
        } while (p != end);
        block->count = end - begin;
        block->first = begin - (CARD_Particle *)block->parts;
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
