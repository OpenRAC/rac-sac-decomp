/* GENPAR_TorpedoAirEmit__FiPC23GENPAR_TorpedoAirConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff -- 2488 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the air bubbles of a torpedo inside a cone. Each one follows the velocity of the caller and is pushed away from the tip. The particles remember the matrix of the torpedo. The second routine updates and draws the particles of the system declared next in the module.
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
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x200];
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
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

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

extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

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


/* The particle draws may drop objects when the frame has no room left. */
static __inline__ void BeginDrops(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

/* The color with another alpha. */
static __inline__ unsigned int WithAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

typedef struct GENPAR_TorpedoAirConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSize;                          /* 0x08 */
    char pad_0C[0xC];
    float minSpeed;                         /* 0x18 */
    char pad_1C[0x4];
    float lifeScale;                        /* 0x20 */
    float sizeScale;                        /* 0x24 */
    char pad_28[0x8];
    float speedScale;                       /* 0x30 */
} GENPAR_TorpedoAirConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 apex;                              /* 0x24 */
    char pad_30[4];
    float minDistance;                      /* 0x34 */
    float maxDistance;                      /* 0x38 */
    float minTurn;                          /* 0x3C */
    float maxTurn;                          /* 0x40 */
    float distanceScale;                    /* 0x44 */
    float spreadScale;                      /* 0x48 */
    float turnScale;                        /* 0x4C */
} GENPAR_ConeVolume;

typedef struct TorpedoAirParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_TorpedoAirConfig *config;  /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float size;                             /* 0x24 */
    const MATRIX4 *matrix;                  /* 0x28 */
} TorpedoAirParticle;

/* Brings an angle that is at most one turn out of range back to -pi..pi. */
static __inline__ float NormalizeAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

void GENPAR_TorpedoAirEmit__FiPC23GENPAR_TorpedoAirConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(int system, const GENPAR_TorpedoAirConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, const MATRIX4 *matrix, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float minDistance = volume->minDistance;
    float distanceScale = volume->distanceScale;
    float spreadScale = volume->spreadScale;
    float minTurn = volume->minTurn;
    float turnScale = volume->turnScale;
    float apexX = volume->apex.x;
    float apexY = volume->apex.y;
    float apexZ = volume->apex.z;
    float m00 = volume->axisX.x;
    float m01 = volume->axisX.y;
    float m02 = volume->axisX.z;
    float m10 = volume->axisY.x;
    float m11 = volume->axisY.y;
    float m12 = volume->axisY.z;
    float m20 = volume->axisZ.x;
    float m21 = volume->axisZ.y;
    float m22 = volume->axisZ.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        TorpedoAirParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        TorpedoAirParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, size;
            float posX, posY, posZ, velX, velY, velZ, speed;
            float distance, turn, spread, cosTurn, sinTurn, cosSpread, sinSpread, alongX, alongY, dirX, dirY, dirZ;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = apexX + velX * age;
            posY = apexY + velY * age;
            posZ = apexZ + velZ * age;
            random = (float)rand();
            distance = minDistance + distanceScale * random;
            random = (float)rand();
            turn = NormalizeAngle(minTurn + turnScale * random);
            cosTurn = cosf(turn);
            sinTurn = SinFromCos(turn, cosTurn);
            random = (float)rand();
            spread = spreadScale * random + 0.0f;
            cosSpread = cosf(spread);
            sinSpread = SinFromCos(spread, cosSpread);
            alongX = cosTurn * sinSpread;
            alongY = sinTurn * sinSpread;
            dirX = cosSpread * m20 + alongY * m10 + alongX * m00;
            dirY = cosSpread * m21 + alongY * m11 + alongX * m01;
            dirZ = cosSpread * m22 + alongY * m12 + alongX * m02;
            posX += dirX * distance;
            posY += dirY * distance;
            posZ += dirZ * distance;
            random = (float)rand();
            speed = minSpeed + speedScale * random;
            velX += dirX * speed;
            velY += dirY * speed;
            velZ += dirZ * speed;
            p->size = size;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            p->config = config;
            p->matrix = matrix;
            p->life = 1.0f - age * decay;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* One entry of the card buffer of the caller; nothing is written to it here. */
typedef struct CardSlot {
    char pad_00[0x10];
} CardSlot;

typedef struct AirConfig {
    char pad_00[0xC];
    float size;                             /* 0x0C */
    char pad_10[0x18];
    float gravity;                          /* 0x28 */
    float decay;                            /* 0x2C */
} AirConfig;

typedef struct AirParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const AirConfig *config;                /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosA, sinA;                       /* 0x20 */
    float cosStep, sinStep;                 /* 0x28 */
    unsigned int color;                     /* 0x30 */
} AirParticle;

static int func_L17_0EE6B8(CardSlot *cards, int cardCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    CardSlot *cardEnd = cards + cardCount;
    PAR_Group *node;

    BeginDrops(_14DrawObjManager$s_singletonInstance.instance, 70.0f);
    view = context->render;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        AirParticle *p, *end;

        /* Drop the particles whose cards do not fit in the rest of the buffer. */
        if (cardEnd - cards < node->count * 6) {
            node->count = (cardEnd - cards) / 6;
            if (node->count == 0)
                continue;
        }
        p = (AirParticle *)node->data + node->first;
        end = p + node->count;

        do {
            const AirConfig *config = p->config;
            float life = p->life - config->decay;
            float vx, vy, vz, px, py, pz;
            float c, s, ds, dc, cosA, sinA;
            float half;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vx = p->velocity.x;
            vy = p->velocity.y + config->gravity;
            vz = p->velocity.z;
            p->velocity.y = vy;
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
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, half, next);
            color = WithAlpha(p->color, (int)((float)((p->color >> 24) & 0xFFu) * life));
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
next:
            p++;
        } while (p != end);
        node->count = end - ((AirParticle *)node->data + node->first);
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
