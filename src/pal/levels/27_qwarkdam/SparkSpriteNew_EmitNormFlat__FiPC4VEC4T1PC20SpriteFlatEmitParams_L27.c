/* SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams -- 3480 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits flat sparks from a point, thrown along a normal, with random speed,
 * size, spin, life and colour taken from the ranges of the parameters.
 * The second routine moves and draws the falling sparks of the system declared
 * next in the module, each stretched along its velocity.
 * One result of rand() is dropped before the loop over the sparks. The height of
 * a new spark is stored twice, the second time a little raised. A zero is added to
 * the distance of a new spark from the point.
 *
 * Adapted from rac-sac-decomp src/levels/23_qwark/SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams_L23.c.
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
    DrawObj obj3D[0x300];
    DrawObj obj2D[0x2BC];
    AMtx mtx[0x300];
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

extern unsigned int PAR_GetSystemMaterial__Fi(int index);
extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);

/* The camera of the frame being drawn. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    VEC3 axisX;                             /* 0x40 */
    int pad_4C;
    VEC3 axisY;                             /* 0x50 */
    int pad_5C;
    char pad_60[0x10];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    int pad_C8;
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct RenderContext {
    const Camera *camera;                   /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} RenderContext;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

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

typedef struct FallingSpark {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    float gravity;                          /* 0x18 */
    float floorY;                           /* 0x1C */
    float width;                            /* 0x20 */
    float scale;                            /* 0x24 */
    float shrink;                           /* 0x28 */
    float growth;                           /* 0x2C */
    float length;                           /* 0x30 */
    unsigned int color;                     /* 0x34 */
} FallingSpark;

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);
extern float fabsf(float x);

static __inline__ void BeginDrop(float rate)
{
    DrawObjManager *mgr = _14DrawObjManager$s_singletonInstance.instance;

    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

static __inline__ void EndDrop(DrawObjManager *mgr)
{
    mgr->dropObjs = 0;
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

/* Raises a value by one step, up to a limit. */
static __inline__ void Grow(float *value, float step, const float *limit)
{
    *value += step;
    if (*value > *limit) {
        *value = *limit;
    }
}

/* Moves the falling sparks of a group, shrinks those on the floor and draws them. */
void *SparkSprite_DrawFalling(VEC4 *packet, int packetSize, ParBlock *group, const RenderContext *context)
{
    VEC4 *packetEnd = packet + packetSize;
    const Camera *camera;
    ParBlock *block;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    float rightX, rightY, rightZ, upX, upY, upZ;

    BeginDrop(60.0f);
    camera = context->camera;
    limitX = camera->limitX;
    limitY = camera->limitY;
    scaleX = camera->scaleX;
    scaleY = camera->scaleY;
    m00 = camera->m[0][0];
    m01 = camera->m[0][1];
    m03 = camera->m[0][3];
    m10 = camera->m[1][0];
    m11 = camera->m[1][1];
    m13 = camera->m[1][3];
    m20 = camera->m[2][0];
    m21 = camera->m[2][1];
    m23 = camera->m[2][3];
    m30 = camera->m[3][0];
    m31 = camera->m[3][1];
    m33 = camera->m[3][3];
    rightX = camera->axisX.x;
    rightY = camera->axisX.y;
    rightZ = camera->axisX.z;
    upX = camera->axisY.x;
    upY = camera->axisY.y;
    upZ = camera->axisY.z;
    for (block = group->next; block != group; block = block->next) {
        unsigned int room = packetEnd - packet;
        FallingSpark *p, *last;

        if (block->count * 6 > room) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (FallingSpark *)block->data + block->start;
        last = p + block->count;
        do {
            VEC3 *vel = &p->vel;
            float velX, velY, velZ, lengthSq, sine, cosine;
            float x, y, w, inv, sx, sy, lx, ly, cosX, sinX, sinY, cosY, extentX, extentY;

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
                    float limit = 1.0f;

                    Grow(&p->scale, p->growth, &limit);
                }
                vel->y += p->gravity;
                p->pos.x += vel->x;
                p->pos.y += vel->y;
                p->pos.z += vel->z;
            }
            velX = vel->x;
            velY = vel->y;
            velZ = vel->z;
            lengthSq = velX * velX + velY * velY + velZ * velZ;
            if (lengthSq < 0.001f * 0.001f) {
                cosine = 1.0f;
                sine = 0.0f;
            } else {
                float scale = -1.0f / sqrtf(lengthSq);

                cosine = scale * (velX * rightX + velY * rightY + velZ * rightZ);
                sine = scale * (velX * upX + velY * upY + velZ * upZ);
            }
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = p->pos.x * m00 + p->pos.y * m10 + p->pos.z * m20 + m30;
                y = p->pos.x * m01 + p->pos.y * m11 + p->pos.z * m21 + m31;
                w = p->pos.x * m03 + p->pos.y * m13 + p->pos.z * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                sy = scaleY * (p->width * p->scale * inv);
                ly = scaleY * (p->length * inv);
                sinY = sine * sy;
                cosY = cosine * ly;
                extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                sx = scaleX * (p->width * p->scale * inv);
                lx = scaleX * (p->length * inv);
                cosX = cosine * sx;
                sinX = sine * lx;
                extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            {
                unsigned int color = p->color;
                float angle = atan2f(sine, cosine);

                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &p->pos, PAR_GetSystemMaterial__Fi(group->material),
                    p->width * p->scale, p->length, color, angle, 0, 0.0f, 1.0f, 0.0f, 1.0f);
            }
        next:
            p++;
        } while (p != last);
        block->count = last - ((FallingSpark *)block->data + block->start);
    }
    EndDrop(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
