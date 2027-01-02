/* EmitParticles__FiPC19DEBRIS_PlaneEmitteriff -- 3792 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits pieces of debris that fly away from a point into a cone around the axis of a matrix, each one
 * with its own size, life, speed, color, turning axis and cell of the texture. The function that
 * follows moves the dust cards of a group, turns them and draws those that are on the screen.
 * As in the retail code, the emission time and its step are not used, and the step between two cells of
 * the texture and the size of a cell are kept as separate values although they are equal.
 * The smallest radius is a constant zero that the retail code adds as well. The retail code also draws
 * one random number before the loop without using it, asks for the width of the texture a second time to
 * get its height, and copies the direction twice before turning it. The card renderer computes the first
 * texture coordinates as zero divided by the size of the texture, which is always zero.
 */

typedef struct { unsigned char c[4]; } APERGBA;

/* The coordinates as members or as an array; this file does not use the array. */
typedef struct {
    union {
        struct { float x, y, z; } s;
        float v[3];
    } u;
} VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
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

typedef struct DEBRIS_Config {
    float radius;                           /* 0x00 */
    float size0, size1;                     /* 0x04 */
    float speed0, speed1;                   /* 0x0C */
    float field_14;                         /* 0x14 */
    unsigned int life0, life1;              /* 0x18 */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
    unsigned int color0, color1;            /* 0x28 */
    unsigned short rows;                    /* 0x30 */
    unsigned short columns;                 /* 0x32 */
} DEBRIS_Config;

typedef struct DEBRIS_PlaneEmitter {
    VEC3 center;                            /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    const MATRIX4 *mtx;                     /* 0x18 */
    float cosine0, cosine1;                 /* 0x1C, cosines of the angles to the axis */
    float field_24;                         /* 0x24 */
    const DEBRIS_Config *config;            /* 0x28 */
} DEBRIS_PlaneEmitter;

typedef struct DEBRIS_Particle {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
    float field_28;                         /* 0x28 */
    float field_2C;                         /* 0x2C */
    unsigned int uv0;                       /* 0x30 */
    unsigned int uv1;                       /* 0x34 */
    short axis;                             /* 0x38 */
    short life;                             /* 0x3A */
} DEBRIS_Particle;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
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

typedef struct DUST_Particle {
    float time;                             /* 0x00, runs down to zero */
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
    float drag;                             /* 0x44 */
    float dragY;                            /* 0x48 */
    const MATRIX4 *parent;                  /* 0x4C, or none */
} DUST_Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float fabsf(float x);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

/* The view values that the particle loops keep in local variables. */
#define LOAD_VIEW(view) \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m33 = (view)->m[3][3]


/* Projects a rotated card on the screen; jumps to the label when the card is behind the camera or off the screen. */
#define SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY, sinH, cosH; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - fabsf(cosA * halfW) - fabsf(sinA * halfW); \
        sinH = sinA * halfH; \
        cosH = cosA * halfH; \
        nearY = fabsf(screenY) - fabsf(sinH) - fabsf(cosH); \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

static __inline__ unsigned int PackColor(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    unsigned int color = alpha << 24;

    color |= blue << 16;
    color |= green << 8;
    color |= red;
    return color;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->u.s.x = x;
    dst->u.s.y = y;
    dst->u.s.z = z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *step)
{
    v->u.s.x += step->u.s.x;
    v->u.s.y += step->u.s.y;
    v->u.s.z += step->u.s.z;
}

void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int system, const DEBRIS_PlaneEmitter *e, int wanted, float age, float step)
{
    int count;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    float sizeMin = e->config->size0;
    float sizeRange = (e->config->size1 - sizeMin) * 4.656613e-10f;
    float radiusRange = e->config->radius * 4.656613e-10f;
    float lifeMin = e->config->life0;
    float lifeRange = (e->config->life1 - lifeMin) * 4.656613e-10f;
    const VEC3 *velocity = &e->velocity;
    unsigned short rows = e->config->rows;
    unsigned short columns = e->config->columns;
    unsigned int cells = rows * columns;
    float field_24 = e->field_24;
    float cosineMin = e->cosine0;
    float cosineRange = (e->cosine1 - cosineMin) * 4.656613e-10f;
    unsigned int texture = PAR_GetSystemMaterial__Fi(system) >> 20;
    unsigned int width = TEXMGR_GetWidth__FUi(texture);
    unsigned int height = TEXMGR_GetWidth__FUi(texture);
    unsigned int stepU = width / columns;
    unsigned int sizeU = stepU;
    unsigned int stepV = height / rows;
    unsigned int sizeV = stepV;
    float field_20 = e->config->field_20;
    float config_24 = e->config->field_24;
    float field_14 = e->config->field_14;
    const MATRIX4 *mtx = e->mtx;
    unsigned int color0 = e->config->color0;
    unsigned int color1 = e->config->color1;
    float alphaMin = (color0 >> 24) & 0xFF;
    float redMin = color0 & 0xFF;
    float greenMin = (color0 >> 8) & 0xFF;
    float blueMin = (color0 >> 16) & 0xFF;
    float alphaRange = (((color1 >> 24) & 0xFF) - alphaMin) * 4.656613e-10f;
    float redRange = ((color1 & 0xFF) - redMin) * 4.656613e-10f;
    float greenRange = (((color1 >> 8) & 0xFF) - greenMin) * 4.656613e-10f;
    float blueRange = (((color1 >> 16) & 0xFF) - blueMin) * 4.656613e-10f;
    float centerX = e->center.u.s.x;
    float centerY = e->center.u.s.y;
    float centerZ = e->center.u.s.z;
    DEBRIS_Particle *parts;
    DEBRIS_Particle *p;
    DEBRIS_Particle *end;

    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float sizeRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float cosineRand = rand();
            float azimuthRand = rand();
            float axisRand = rand();
            float cellRand = rand();
            float colorRand = rand();
            float radius = 0.0f + radiusRange * radiusRand;
            float size = sizeMin + sizeRange * sizeRand;
            unsigned int life = (unsigned int)(lifeMin + lifeRange * lifeRand);
            float speed = speedMin + speedRange * speedRand;
            float cosine = cosineMin + cosineRange * cosineRand;
            float azimuth = azimuthRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            unsigned int axis = (unsigned int)axisRand >> 28;
            unsigned int cell = ((unsigned int)cellRand >> 15) % cells;
            unsigned int u = cell / rows * stepU;
            unsigned int v = cell % rows * stepV;
            unsigned int u1 = u + sizeU;
            unsigned int v1 = v + sizeV;

            if (axis >= 4) {
                p->axis = axis - 4;
                p->uv0 = u | (v1 << 16);
                p->uv1 = u1 | (v << 16);
            } else {
                p->axis = axis;
                p->uv0 = u | (v << 16);
                p->uv1 = u1 | (v1 << 16);
            }
            {
                float azimuthCosine = cosf(azimuth);
                float azimuthSine = SineOf(azimuth, azimuthCosine);
                float sine = sqrtf(1.0f - cosine * cosine);
                VEC3 local, unit;
                VEC3 dir = {azimuthCosine * sine, azimuthSine * sine, cosine};
                unsigned int alpha, red, green, blue;

                unit = dir;
                local = unit;
                VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&dir, mtx, &local);
                alpha = (unsigned int)(alphaMin + alphaRange * colorRand);
                red = (unsigned int)(redMin + redRange * colorRand);
                green = (unsigned int)(greenMin + greenRange * colorRand);
                blue = (unsigned int)(blueMin + blueRange * colorRand);
                p->field_24 = field_14;
                VEC_Set(&p->pos, centerX + dir.u.s.x * radius, centerY + dir.u.s.y * radius, centerZ + dir.u.s.z * radius);
                VEC_Set(&p->vel, dir.u.s.x * speed, dir.u.s.y * speed, dir.u.s.z * speed);
                AddTo(&p->vel, velocity);
                p->color = PackColor(red, green, blue, alpha);
                p->size = size;
                p->life = life;
                p->field_20 = field_24;
                p->field_2C = config_24;
                p->field_28 = field_20;
            }
        }
        wanted -= count;
    }
}

/* The particle draws may drop objects when the frame has no room left. */
static __inline__ void BeginDrops(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

/* The same with the horizontal parts first. */
static __inline__ void VEC_SetHorizontal(VEC3 *dst, float x, float y, float z)
{
    dst->u.s.x = x;
    dst->u.s.z = z;
    dst->u.s.y = y;
}

static int func_L08_0DE728(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    unsigned int width, height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    BeginDrops(_14DrawObjManager$s_singletonInstance.instance, 80.0f);
    view = context->render;
    width = context->width;
    height = context->height;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        DUST_Particle *begin = (DUST_Particle *)node->data + node->first;
        DUST_Particle *end = begin + node->count;
        DUST_Particle *p = begin;

        do {
            float time = p->time;
            float velX, velY, velZ, posX, posY, posZ, worldX, worldY, worldZ;
            float drag, c, s, dc, ds, cosA, sinA, size;
            unsigned int color;
            VEC3 world;

            if (time < 0.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                    continue;
                }
                *p = *--end;
                continue;
            }
            drag = p->drag;
            velX = p->vel.u.s.x * drag;
            velY = p->vel.u.s.y * p->dragY - p->gravity;
            velZ = p->vel.u.s.z * drag;
            VEC_SetHorizontal(&p->vel, velX, velY, velZ);
            p->time = time - p->rate;
            posX = p->pos.u.s.x + velX;
            posY = p->pos.u.s.y + velY;
            posZ = p->pos.u.s.z + velZ;
            VEC_Set(&p->pos, posX, posY, posZ);
            worldX = posX;
            worldY = posY;
            worldZ = posZ;
            if (p->parent != 0) {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&world, p->parent, &p->pos);
                worldX = world.u.s.x;
                worldY = world.u.s.y;
                worldZ = world.u.s.z;
            }
            ds = p->spinSine;
            dc = p->spinCosine;
            c = p->cosine;
            s = p->sine;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            size = p->size + time * p->growth;
            p->sine = sinA;
            p->cosine = cosA;
            SKIP_HIDDEN_CARD(worldX, worldY, worldZ, cosA, sinA, size, next);
            color = p->color | ((unsigned int)(p->alpha * time) << 24);
            VEC_Set(&world, worldX, worldY, worldZ);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &world, PAR_GetSystemMaterial__Fi(group->system),
                size, size, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
next:
            p++;
        } while (p != end);
        node->count = end - begin;
        node->first = begin - (DUST_Particle *)node->data;
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
