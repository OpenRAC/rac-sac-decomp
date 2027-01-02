/* SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams -- 3480 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits flat sparks from a point, thrown along a normal, with random speed,
 * size, spin, life and colour taken from the ranges of the parameters. The
 * second function moves and draws the flat sparks of another system.
 * One rand() result is dropped before the first spark is filled.
 * The height of a new spark is stored, then stored again a little higher.
 * A zero is added to the random distance of a spark along the normal.
 * Adapted from rac-sac-decomp src/levels/shared/SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams_L01.c.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct { unsigned char c[4]; } APERGBA;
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
    DrawObj obj3D[0x190];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x109];
    BinMap materials;
    short n3D;
    short n2D;
    unsigned short nMesh;
    short nMtx;
    DrawVert vert[0x2000];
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

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

typedef ParBlock PAR_Group;
extern unsigned int PAR_GetSystemMaterial__Fi(int index);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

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
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

/* A falling spark of the second function. */
typedef struct FlatSpark {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    float gravity;                          /* 0x18 */
    float floorY;                           /* 0x1C */
    float width;                            /* 0x20 */
    float scale;                            /* 0x24 */
    float shrink;                           /* 0x28 */
    float growth;                           /* 0x2C */
    float height;                           /* 0x30 */
    unsigned int color;                     /* 0x34 */
} FlatSpark;

extern float fabsf(float x);

typedef struct SpriteFlatEmitParams {
    float gravity;                          /* 0x00 */
    float radius;                           /* 0x04 */
    float speedMin, speedMax;               /* 0x08 */
    float sizeStartMin, sizeStartMax;       /* 0x10 */
    float sizeEndMin, sizeEndMax;           /* 0x18 */
    float angleMin, angleMax;               /* 0x20 */
    float spinMin, spinMax;                 /* 0x28 */
    float lifeMin, lifeMax;                 /* 0x30 */
    unsigned int colorMin, colorMax;        /* 0x38 */
    int countMin, countMax;                 /* 0x40 */
} SpriteFlatEmitParams;

typedef struct SparkSpriteNew {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    float size;                             /* 0x18 */
    float life;                             /* 0x1C */
    float lifeStep;                         /* 0x20 */
    float angleCos;                         /* 0x24 */
    float angleSin;                         /* 0x28 */
    float spinSin;                          /* 0x2C */
    float spinCos;                          /* 0x30 */
    float sizeStep;                         /* 0x34 */
    float gravity;                          /* 0x38 */
    unsigned int color;                     /* 0x3C */
} SparkSpriteNew;

extern SparkSpriteNew *PAR_Emit__FPiii(int *count, int index, int wanted);

static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

static __inline__ int RandomInt(int min, int max)
{
    if (min == max) {
        return min;
    }
    return min + RandomBelow(max - min);
}

/* A random value of a range; roll is the raw result of rand(). */
static __inline__ float Pick(float min, float scale, float roll)
{
    return min + scale * roll;
}

static __inline__ float Channel(unsigned int color, int shift)
{
    return (color >> shift) & 0xFF;
}

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* Wraps an angle to the range -3.1415927f .. 3.1415927f. */
static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        return angle - 6.2831855f;
    }
    if (angle < -3.1415927f) {
        return angle + 6.2831855f;
    }
    return angle;
}

static __inline__ void AlongNormal(VEC3 *out, const VEC4 *origin, const VEC4 *normal, float distance)
{
    out->x = origin->x + normal->x * distance;
    out->y = origin->y + normal->y * distance;
    out->z = origin->z + normal->z * distance;
}

static __inline__ void ScaleNormal(VEC3 *out, const VEC4 *normal, float scale)
{
    out->x = scale * normal->x;
    out->y = scale * normal->y;
    out->z = scale * normal->z;
}

void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int index, const VEC4 *origin, const VEC4 *normal,
    const SpriteFlatEmitParams *params)
{
    int count;
    int i;
    SparkSpriteNew *p;
    float angleMin, angleRange, radiusRange, speedMin, speedRange, sizeStartMin, sizeStartRange;
    float sizeEndMin, sizeEndRange, lifeMin, lifeRange, spinMin, spinRange;
    float redMin, greenMin, blueMin, alphaMin;
    float redMax, greenMax, blueMax, alphaMax;

    count = RandomInt(params->countMin, params->countMax);
    p = PAR_Emit__FPiii(&count, index, count);
    if (count == 0) {
        return;
    }
    if (params->angleMax - params->angleMin >= 6.2831855f - 0.01f) {
        angleMin = params->angleMin;
        angleRange = (params->angleMax - params->angleMin) * 4.656612873e-10f;
    } else {
        angleMin = params->angleMin + (atan2f(-normal->z, -normal->x) - 3.1415927f / 2);
        angleRange = (params->angleMax - params->angleMin) * 4.656612873e-10f;
    }
    radiusRange = params->radius * 4.656612873e-10f;
    speedMin = params->speedMin;
    speedRange = (params->speedMax - params->speedMin) * 4.656612873e-10f;
    sizeStartMin = params->sizeStartMin;
    sizeStartRange = (params->sizeStartMax - params->sizeStartMin) * 4.656612873e-10f;
    sizeEndMin = params->sizeEndMin;
    sizeEndRange = (params->sizeEndMax - params->sizeEndMin) * 4.656612873e-10f;
    lifeMin = params->lifeMin;
    lifeRange = (params->lifeMax - params->lifeMin) * 4.656612873e-10f;
    spinMin = params->spinMin;
    spinRange = (params->spinMax - params->spinMin) * 4.656612873e-10f;
    redMin = Channel(params->colorMin, 0);
    greenMin = Channel(params->colorMin, 8);
    blueMin = Channel(params->colorMin, 16);
    alphaMin = Channel(params->colorMin, 24);
    redMax = Channel(params->colorMax, 0);
    greenMax = Channel(params->colorMax, 8);
    blueMax = Channel(params->colorMax, 16);
    alphaMax = Channel(params->colorMax, 24);
    {
        float redRange = (redMax - redMin) * 4.656612873e-10f;
        float greenRange = (greenMax - greenMin) * 4.656612873e-10f;
        float blueRange = (blueMax - blueMin) * 4.656612873e-10f;
        float alphaRange = (alphaMax - alphaMin) * 4.656612873e-10f;

        rand();
        for (i = 0; i < count; i++, p++) {
            float shade, rollAngle, rollRadius, rollSpeed, rollStart, rollEnd, rollLife, rollSpin;
            float angle, radius, speed, sizeStart, sizeEnd, life, spin, cosine, sine, rate;
            unsigned int color;

            shade = rand();
            rollAngle = rand();
            rollRadius = rand();
            rollSpeed = rand();
            rollStart = rand();
            rollEnd = rand();
            rollLife = rand();
            rollSpin = rand();
            color = (int)(alphaMin + shade * alphaRange) << 24;
            color |= (int)(blueMin + shade * blueRange) << 16;
            color |= (int)(greenMin + shade * greenRange) << 8;
            color |= (int)(redMin + shade * redRange);
            p->color = color;
            radius = 0.0f + radiusRange * rollRadius;
            speed = Pick(speedMin, speedRange, rollSpeed);
            angle = Pick(angleMin, angleRange, rollAngle);
            sizeStart = Pick(sizeStartMin, sizeStartRange, rollStart);
            sizeEnd = Pick(sizeEndMin, sizeEndRange, rollEnd);
            life = Pick(lifeMin, lifeRange, rollLife);
            spin = Pick(spinMin, spinRange, rollSpin);
            AlongNormal(&p->pos, origin, normal, radius);
            p->pos.y += 0.05f;
            ScaleNormal(&p->vel, normal, speed);
            angle = WrapAngle(angle);
            cosine = cosf(angle);
            sine = SineOf(angle, cosine);
            p->angleCos = cosine;
            p->angleSin = sine;
            cosine = cosf(spin);
            sine = SineOf(spin, cosine);
            p->spinSin = sine;
            p->spinCos = cosine;
            rate = 1.0f / life;
            p->size = sizeStart;
            p->life = 1.0f;
            p->lifeStep = rate;
            p->sizeStep = (sizeEnd - sizeStart) * rate;
            p->gravity = params->gravity;
        }
    }
}

/* Lets the manager drop some of the draw objects while a system is drawn. */
static __inline__ void BeginDrop(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void EndDrop(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
}

/* Keeps a value at or below a limit. */
static __inline__ void ClampMax(float *v, const float *max)
{
    if (*v > *max) {
        *v = *max;
    }
}

static __inline__ void AddVec3(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

/* Second function of the unit. Moves the flat sparks of a group: they swell while they fall, shrink away once
 * they are on the floor, and are drawn as cards turned along their velocity. */
static int func_L29_168E18(VEC4 *packet, int packetSize, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    VEC4 *packetEnd;
    const DRAW_RenderContext *render;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    float v00, v01, v02, v10, v11, v12;
    ParBlock *block;

    BeginDrop(_14DrawObjManager$s_singletonInstance.instance, 60.0f);
    render = context->render;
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
    v00 = render->view[0][0];
    v01 = render->view[0][1];
    v02 = render->view[0][2];
    v10 = render->view[1][0];
    v11 = render->view[1][1];
    v12 = render->view[1][2];
    packetEnd = packet + packetSize;
    for (block = group->next; block != group; block = block->next) {
        unsigned int room = packetEnd - packet;
        FlatSpark *p, *last;

        if (block->count * 6 > room) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (FlatSpark *)block->data + block->start;
        last = p + block->count;
        do {
            float vx, vy, vz, speed, length, scale, dotX, dotY, cosA, sinA;
            float px, py, pz, x, y, w, inv, halfW, halfH, cosX, sinX, sinY, cosY, extentX, extentY;

            if (p->pos.y <= p->floorY) {
                if (p->scale <= 1.0f) {
                    p->scale -= p->shrink;
                }
                if (p->scale <= 0.0f) {
                    *p = *--last;
                    continue;
                }
            } else {
                if (p->scale <= 1.0f) {
                    float full = 1.0f;

                    p->scale += p->growth;
                    ClampMax(&p->scale, &full);
                }
                p->vel.y += p->gravity;
                AddVec3(&p->pos, &p->vel);
            }
            vx = p->vel.x;
            vy = p->vel.y;
            vz = p->vel.z;
            speed = vx * vx + vy * vy + vz * vz;
            if (speed < 0.001f * 0.001f) {
                cosA = 1.0f;
                sinA = 0.0f;
            } else {
                length = sqrtf(speed);
                dotX = vx * v00 + vy * v01 + vz * v02;
                dotY = vx * v10 + vy * v11 + vz * v12;
                scale = -1.0f / length;
                cosA = scale * dotX;
                sinA = scale * dotY;
            }
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                px = p->pos.x;
                py = p->pos.y;
                pz = p->pos.z;
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                halfW = p->width * p->scale * inv;
                halfH = p->height * inv;
                cosX = cosA * (scaleX * halfW);
                sinX = sinA * (scaleX * halfH);
                sinY = sinA * (scaleY * halfW);
                cosY = cosA * (scaleY * halfH);
                extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            {
                unsigned int color = p->color;
                float angle = atan2f(sinA, cosA);

                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &p->pos,
                    PAR_GetSystemMaterial__Fi(group->material), p->width * p->scale, p->height, color, angle, 0,
                    0.0f, 1.0f, 0.0f, 1.0f);
            }
        next:
            p++;
        } while (p != last);
        block->count = last - ((FlatSpark *)block->data + block->start);
    }
    EndDrop(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
