/* GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC19GENPAR_SphereVolumeiff -- 2300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the smoke at the center of a breaking crate: each particle starts at a random place of a sphere and turns at a
 * random speed. Then comes the routine that moves and draws the particle system declared next.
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

extern float floorf(float value);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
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


static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* The particle draws may drop objects when the frame has no room left. */
static __inline__ void BeginDrops(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

/* rand() goes up to 2^31. */

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct GENPAR_CrateSmokeCenterConfig {
    char pad_00[0x14];
    float spin;                             /* 0x14 */
    char pad_18[4];
    float decay;                            /* 0x1C */
    char pad_20[0x10];
    float spinStep;                         /* 0x30 */
} GENPAR_CrateSmokeCenterConfig;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float pad_10;
    float radiusStep;                       /* 0x14 */
} GENPAR_SphereVolume;

typedef struct CrateSmokeCenterParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_CrateSmokeCenterConfig *config; /* 0x10 */
    float cosA;                             /* 0x14 */
    float sinA;                             /* 0x18 */
    float cosStep;                          /* 0x1C */
    float sinStep;                          /* 0x20 */
} CrateSmokeCenterParticle;

void GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC19GENPAR_SphereVolumeiff(int system,
    const GENPAR_CrateSmokeCenterConfig *config, const GENPAR_SphereVolume *volume, int wanted, float time, float timeStep)
{
    float spin = config->spin;
    float spinStep = config->spinStep;
    float radius = volume->radius;
    float radiusStep = volume->radiusStep;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float now = time;
    int count;

    rand();
    while (wanted > 0) {
        CrateSmokeCenterParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        CrateSmokeCenterParticle *end;
        CrateSmokeCenterParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            VEC3 *v = &p->pos;
            float r, age, x, y, z;
            float dist, theta, cosT, sinT, sinP, dirX, dirY, dirZ;
            float heading, spinAngle, cosH, sinH, cosS, sinS;

            age = 1.0f - now;
            x = centerX;
            y = centerY;
            z = centerZ;
            /* A random direction around the center, at a random distance. */
            r = rand();
            dist = radius + radiusStep * r;
            r = rand();
            dirZ = -1.0f + (2.0f * 4.6566128730773926e-10f) * r;
            r = rand();
            theta = -3.14159265f + (6.2831853f * 4.6566128730773926e-10f) * r;
            cosT = cosf(theta);
            sinT = SinFromCos(theta, cosT);
            sinP = sqrtf(1.0f - dirZ * dirZ);
            dirX = cosT * sinP;
            dirY = sinT * sinP;
            x += dirX * dist;
            y += dirY * dist;
            z += dirZ * dist;

            r = rand();
            heading = -3.14159265f + (6.2831853f * 4.6566128730773926e-10f) * r;
            r = rand();
            spinAngle = spin + spinStep * r;
            r = rand();
            r = floorf(r * 4.6566128730773926e-10f + 0.5f);
            spinAngle *= 1.0f - 2.0f * r;
            cosH = cosf(heading);
            sinH = SinFromCos(heading, cosH);
            cosS = cosf(spinAngle);
            sinS = SinFromCos(spinAngle, cosS);
            p->cosA = cosH;
            p->sinA = sinH;
            p->cosStep = cosS;
            p->sinStep = sinS;
            v->x = x;
            v->y = y;
            v->z = z;
            p->life = 1.0f - age * config->decay;
            p->config = config;
            now += timeStep;
        }
        wanted -= count;
    }
}

/* The particle systems that follow the emitter in the original file, one per level. */
typedef struct DragSmokeConfig {
    char pad_00[0x14];
    float size;                             /* 0x14 */
    char pad_18[0xC];
    float drag;                             /* 0x24 */
    float decay;                            /* 0x28 */
    char pad_2C[0x4];
    float growth;                           /* 0x30 */
    float fadeRate;                         /* 0x34 */
    unsigned int color;                     /* 0x38 */
    float alpha;                            /* 0x3C */
} DragSmokeConfig;

typedef struct DragSmokeParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const DragSmokeConfig *config;          /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosA, sinA;                       /* 0x20 */
    float cosStep, sinStep;                 /* 0x28 */
} DragSmokeParticle;

static int func_L09_171AE8(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
        DragSmokeParticle *p = (DragSmokeParticle *)node->data + node->first;
        DragSmokeParticle *end = p + node->count;

        do {
            const DragSmokeConfig *config = p->config;
            float life = p->life - config->decay;
            float vx, vy, vz, px, py, pz;
            float c, s, ds, dc, cosA, sinA;
            float half, fade;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vx = p->velocity.x * config->drag;
            vy = p->velocity.y * config->drag;
            vz = p->velocity.z * config->drag;
            px = p->pos.x + vx;
            py = p->pos.y + vy;
            pz = p->pos.z + vz;
            p->velocity.x = vx;
            p->velocity.z = vz;
            p->velocity.y = vy;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = config->size + config->growth * life;
            fade = MinFloat(1.0f, config->fadeRate * life);
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, half, next);
            color = config->color | ((int)(config->alpha * fade) << 24);
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
next:
            p++;
        } while (p != end);
        node->count = end - ((DragSmokeParticle *)node->data + node->first);
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
