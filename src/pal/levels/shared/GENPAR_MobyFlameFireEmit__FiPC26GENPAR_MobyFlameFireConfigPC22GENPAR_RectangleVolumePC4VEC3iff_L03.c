/* GENPAR_MobyFlameFireEmit__FiPC26GENPAR_MobyFlameFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff -- 3216 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the flames of a burning moby: each particle starts anywhere in a rectangle, follows the given velocity plus a push
 * away from the rectangle, turns at a random speed and takes a random colour between the two colours of the configuration.
 * Then comes the routine that moves and draws the particle system declared next.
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
extern float atan2f(float y, float x);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float angle, int unused, float u0, float u1, float v0, float v1);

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

/* Adds one more channel to a packed color. */
static __inline__ unsigned int AddChannel(unsigned int color, unsigned int channel)
{
    return color | channel;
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

typedef struct GENPAR_MobyFlameFireConfig {
    float lifetime;                         /* 0x00 */
    float pad_04;
    float size;                             /* 0x08 */
    char pad_0C[0x10];
    unsigned int colorLow;                  /* 0x1C */
    unsigned int colorHigh;                 /* 0x20 */
    float speed;                            /* 0x24 */
    char pad_28[4];
    float spin;                             /* 0x2C */
    char pad_30[4];
    float lifetimeStep;                     /* 0x34 */
    float sizeStep;                         /* 0x38 */
    char pad_3C[0x18];
    float speedStep;                        /* 0x54 */
    float spinStep;                         /* 0x58 */
} GENPAR_MobyFlameFireConfig;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                             /* 0x00 */
    VEC3 sideB;                             /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    VEC3 center;                            /* 0x24 */
} GENPAR_RectangleVolume;

typedef struct MobyFlameFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_MobyFlameFireConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA;                             /* 0x24 */
    float sinA;                             /* 0x28 */
    float cosStep;                          /* 0x2C */
    float sinStep;                          /* 0x30 */
    int color;                              /* 0x34 */
} MobyFlameFireParticle;

void GENPAR_MobyFlameFireEmit__FiPC26GENPAR_MobyFlameFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system,
    const GENPAR_MobyFlameFireConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float lifetime = config->lifetime;
    float lifetimeStep = config->lifetimeStep;
    float size = config->size;
    float sizeStep = config->sizeStep;
    float spin = config->spin;
    float spinStep = config->spinStep;
    float red = config->colorLow & 0xFF;
    float green = (config->colorLow >> 8) & 0xFF;
    float blue = (config->colorLow >> 16) & 0xFF;
    float alpha = (config->colorLow >> 24) & 0xFF;
    float red2 = config->colorHigh & 0xFF;
    float green2 = (config->colorHigh >> 8) & 0xFF;
    float blue2 = (config->colorHigh >> 16) & 0xFF;
    float alpha2 = (config->colorHigh >> 24) & 0xFF;
    float redStep = (red2 - red) * 4.6566128730773926e-10f;
    float greenStep = (green2 - green) * 4.6566128730773926e-10f;
    float blueStep = (blue2 - blue) * 4.6566128730773926e-10f;
    float alphaStep = (alpha2 - alpha) * 4.6566128730773926e-10f;
    float speed = config->speed;
    float speedStep = config->speedStep;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float ax = volume->sideA.x;
    float ay = volume->sideA.y;
    float az = volume->sideA.z;
    float bx = volume->sideB.x;
    float by = volume->sideB.y;
    float bz = volume->sideB.z;
    float nx = volume->normal.x;
    float ny = volume->normal.y;
    float nz = volume->normal.z;
    float now = time;
    int count;

    rand();
    while (wanted > 0) {
        MobyFlameFireParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        MobyFlameFireParticle *end;
        MobyFlameFireParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            VEC3 *v = &p->velocity;
            float r, decay, scale, age, vx, vy, vz, x, y, z, u, w, push;
            float heading, spinAngle, cosH, sinH, cosS, sinS;
            float cr, cg, cb, ca;
            int color;

            r = rand();
            age = 1.0f - now;
            decay = 1.0f / (lifetime + lifetimeStep * r);
            p->decay = decay;
            r = rand();
            scale = size + sizeStep * r;
            vx = velocity->x;
            vy = velocity->y;
            vz = velocity->z;
            x = centerX + vx * age;
            y = centerY + vy * age;
            z = centerZ + vz * age;

            /* Anywhere in the rectangle, and pushed away from it. */
            r = rand();
            u = -1.0f + (2.0f * 4.6566128730773926e-10f) * r;
            x += ax * u;
            y += ay * u;
            z += az * u;
            r = rand();
            w = -1.0f + (2.0f * 4.6566128730773926e-10f) * r;
            x += bx * w;
            y += by * w;
            z += bz * w;
            r = rand();
            push = speed + speedStep * r;
            vx += nx * push;
            vy += ny * push;
            vz += nz * push;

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
            p->cosA = cosH * scale;
            p->sinA = sinH * scale;
            p->cosStep = cosS;
            p->sinStep = sinS;
            p->pos.x = x;
            p->pos.y = y;
            p->pos.z = z;
            v->x = vx;
            v->y = vy;
            v->z = vz;
            now += timeStep;
            r = rand();
            cr = red + r * redStep;
            r = rand();
            cg = green + r * greenStep;
            r = rand();
            cb = blue + r * blueStep;
            r = rand();
            ca = alpha + r * alphaStep;
            p->config = config;
            color = (int)ca << 24;
            color = AddChannel(color, (int)cb << 16);
            color = AddChannel(color, (int)cg << 8);
            p->color = AddChannel(color, (int)cr);
            p->life = 1.0f - age * decay;
        }
        wanted -= count;
    }
}

/* The particle systems that follow the emitter in the original file, one per level. */
typedef struct WhipFireConfig {
    char pad_00[0x14];
    float size;                             /* 0x14 */
    char pad_18[0x20];
    float fadeRate;                         /* 0x38 */
    float red, green, blue;                 /* 0x3C */
} WhipFireConfig;

typedef struct WhipFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const WhipFireConfig *config;           /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
    int pad_34;                             /* 0x34 */
} WhipFireParticle;

static int func_L03_179258(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    BeginDrops(_14DrawObjManager$s_singletonInstance.instance, 90.0f);
    view = context->render;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        WhipFireParticle *p = (WhipFireParticle *)node->data + node->first;
        WhipFireParticle *end = p + node->count;

        do {
            const WhipFireConfig *config = p->config;
            float life = p->life - p->decay;
            float vx, vy, vz, px, py, pz;
            float c, s, ds, dc, cosA, sinA;
            float half, fade;
            float angle;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vx = p->velocity.x;
            vy = p->velocity.y;
            vz = p->velocity.z;
            px = p->pos.x + vx;
            py = p->pos.y + vy;
            pz = p->pos.z + vz;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = config->size;
            fade = MinFloat(1.0f, config->fadeRate * life);
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, half, next);
            color = (int)(fade * 255.0f) << 24;
            color = AddChannel(color, (int)(config->blue * fade) << 16);
            color = AddChannel(color, (int)(config->green * fade) << 8);
            color = AddChannel(color, (int)(config->red * fade));
            angle = atan2f(sinA, cosA);
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half * 0.3f, half * 0.3f, color, angle, 0, 0.0f, 1.0f, 0.0f, 1.0f);
next:
            p++;
        } while (p != end);
        node->count = end - ((WhipFireParticle *)node->data + node->first);
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
