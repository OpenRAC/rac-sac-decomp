/* EnergyEffect_EmitParticles__FP9PAR_GroupPC27EnergyEffectParticleEmitterPC7MATRIX4i -- 2256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the particles of an energy effect: each one starts at a random place of a ring behind the origin of the
 * matrix, rushes toward it while its size changes, and lives for a random number of frames. The second function
 * moves the drifting smoke of the system for a frame, and draws the puffs that are on the screen.
 *
 * Adapted from rac-sac-decomp src/levels/28_gadgebot/EnergyField_CreateGroup__FP16EnergyFieldGroupPC17EnergyFieldConfigi.c.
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

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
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

extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern float atan2f(float y, float x);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float angle, int unused, float u0, float u1, float v0, float v1);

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

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* What the particles of an energy effect are made from. */
typedef struct EnergyEffectParticleEmitter {
    float radius;                           /* 0x00 */
    float distance;                         /* 0x04 */
    int framesMin;                          /* 0x08 */
    int framesMax;                          /* 0x0C */
    float acceleration;                     /* 0x10 */
    float spinMin;                          /* 0x14 */
    float spinMax;                          /* 0x18 */
    unsigned int startColor;                /* 0x1C */
    unsigned int endColor;                  /* 0x20 */
    float startWidthMin;                    /* 0x24 */
    float startWidthMax;                    /* 0x28 */
    float startHeightMin;                   /* 0x2C */
    float startHeightMax;                   /* 0x30 */
    float endWidthMin;                      /* 0x34 */
    float endWidthMax;                      /* 0x38 */
    float endHeightMin;                     /* 0x3C */
    float endHeightMax;                     /* 0x40 */
} EnergyEffectParticleEmitter;

typedef struct EnergyEffectParticle {
    const struct MATRIX4 *matrix;           /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    float directionX;                       /* 0x10 */
    float directionY;                       /* 0x14 */
    float life;                             /* 0x18 */
    float decay;                            /* 0x1C */
    float speed;                            /* 0x20 */
    float acceleration;                     /* 0x24 */
    float width;                            /* 0x28 */
    float widthStep;                        /* 0x2C */
    float height;                           /* 0x30 */
    float heightStep;                       /* 0x34 */
    float sinSpin;                          /* 0x38 */
    float cosSpin;                          /* 0x3C */
    unsigned int startColor;                /* 0x40 */
    unsigned int endColor;                  /* 0x44 */
    float blend;                            /* 0x48 */
    float blendStep;                        /* 0x4C */
} EnergyEffectParticle;

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern EnergyEffectParticle *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);

/* A random number below the limit, or zero when there is no range. */
static __inline__ int RandomBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

/* Points v along the angle in the XY plane. */
static __inline__ void SetDirection(VEC3 *v, float angle)
{
    v->x = cosf(angle);
    v->y = sinf(angle);
}

/* Scales the XY part of v. */
static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

void EnergyEffect_EmitParticles__FP9PAR_GroupPC27EnergyEffectParticleEmitterPC7MATRIX4i(PAR_Group *group, const EnergyEffectParticleEmitter *emitter, const struct MATRIX4 *matrix, int wanted)
{
    float speed = sqrtf(emitter->distance / emitter->acceleration);

    while (wanted > 0) {
        int count;
        EnergyEffectParticle *first = PAR_Emit__FPiP9PAR_Groupi(&count, group, wanted);
        EnergyEffectParticle *end;
        EnergyEffectParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            float frames = RandomInt(emitter->framesMin, emitter->framesMax);
            float decay = 1.0f / frames;
            float startSize, endSize, angle;

            p->speed = -speed;
            p->acceleration = emitter->acceleration;
            p->life = 1.0f;
            p->decay = decay;
            startSize = RandomRange(emitter->startWidthMin, emitter->startWidthMax);
            endSize = RandomRange(emitter->endWidthMin, emitter->endWidthMax);
            p->width = startSize;
            p->widthStep = (endSize - startSize) * decay;
            startSize = RandomRange(emitter->startHeightMin, emitter->startHeightMax);
            endSize = RandomRange(emitter->endHeightMin, emitter->endHeightMax);
            p->height = startSize;
            p->heightStep = (endSize - startSize) * decay;
            p->blend = 0.0f;
            p->blendStep = decay;
            p->startColor = emitter->startColor;
            p->endColor = emitter->endColor;
            angle = RandomUnit() * 2.0f * 3.14159265f;
            SetDirection(&p->pos, angle);
            Scale(&p->pos, emitter->radius);
            p->pos.z = -emitter->distance;
            p->directionX = p->pos.x;
            p->directionY = p->pos.y;
            angle = RandomRange(emitter->spinMin, emitter->spinMax);
            p->cosSpin = cosf(angle);
            p->sinSpin = sinf(angle);
            p->matrix = matrix;
        }
        wanted -= count;
    }
}

typedef struct DriftSmokeConfig {
    char pad_00[0x18];
    float baseSize;                         /* 0x18 */
    char pad_1C[0x14];
    float lift;                             /* 0x30 */
    char pad_34[8];
    float sizeScale;                        /* 0x3C */
    float fadeScale;                        /* 0x40 */
    unsigned int color;                     /* 0x44 */
    float alpha;                            /* 0x48 */
} DriftSmokeConfig;

typedef struct DriftSmokeParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const DriftSmokeConfig *config;         /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
} DriftSmokeParticle;

/* Brings an angle back between -pi and pi. */
static __inline__ float WrapAngle(float angle)
{
    float half, turns;
    int whole;

    if (0.0f <= angle) half = 3.1415927f;
    else half = -3.1415927f;
    angle += half;
    turns = angle / 6.2831855f;
    whole = (int)turns;
    turns = (float)whole;
    angle = angle - turns * 6.2831855f;
    return angle - half;
}

/* Moves the drifting smoke for a frame, and draws the puffs that are on the screen. */
static int func_L20_0F87F8(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    unsigned int width;
    unsigned int height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    StartDropping(_14DrawObjManager$s_singletonInstance.instance, 65.0f);
    render = context->render;
    width = context->width;
    height = context->height;
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m33 = render->m[3][3];
    for (node = group->next; node != group; node = node->next) {
        DriftSmokeParticle *p = (DriftSmokeParticle *)node->data + node->first;
        DriftSmokeParticle *end = p + node->count;

        do {
            const DriftSmokeConfig *config = p->config;
            float life = p->life - p->decay;
            float cosA, sinA, c, s, cs, ss, size, fade, velY;
            float posX, posY, posZ;
            float x, y, w, inv, sx, sy, cosX, sinX, sinY, cosY, extentX, extentY;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            velY = p->velocity.y + config->lift;
            posX = p->pos.x + p->velocity.x;
            posY = p->pos.y + velY;
            posZ = p->pos.z + p->velocity.z;
            p->velocity.y = velY;
            p->pos.x = posX;
            p->pos.y = posY;
            p->pos.z = posZ;
            ss = p->sinStep;
            cs = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = cs * c - ss * s;
            sinA = cs * s + ss * c;
            size = config->baseSize + config->sizeScale * life;
            fade = MinFloat(1.0f, config->fadeScale * life);
            p->cosA = cosA;
            p->sinA = sinA;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = posX * m00 + posY * m10 + posZ * m20 + m30;
                y = posX * m01 + posY * m11 + posZ * m21 + m31;
                w = posX * m03 + posY * m13 + posZ * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                sx = scaleX * (size * inv);
                sy = scaleY * (size * inv);
                cosX = cosA * sx;
                sinX = sinA * sx;
                sinY = sinA * sy;
                cosY = cosA * sy;
                extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            {
                VEC3 pos;
                unsigned int color = config->color | ((int)(config->alpha * fade) << 24);
                float angle;

                SetVec3(&pos, posX, posY, posZ);
                angle = WrapAngle(atan2f(cosA, sinA));
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    size * 0.5f, size * 0.5f, color, angle, 0,
                    0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - ((DriftSmokeParticle *)node->data + node->first);
    }
    StopDropping(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
