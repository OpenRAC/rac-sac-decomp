/* FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff -- 3572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits fire and smoke puffs at random inside a sphere swept along a segment:
 * each one gets a random direction, speed, size and lighting. The second function
 * ages the trail sparks and draws each one as a card turned along its motion.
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
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);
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

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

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

typedef struct FireSmokeConfig {
    float sizeMin;                          /* 0x00 */
    float sizeMax;                          /* 0x04 */
    float lifeMin;                          /* 0x08 */
    float lifeMax;                          /* 0x0C */
    float speedMin;                         /* 0x10 */
    float speedMax;                         /* 0x14 */
    float opacity;                          /* 0x18 */
    float ambient;                          /* 0x1C */
    float darkest;                          /* 0x20 */
    float diffuse;                          /* 0x24 */
    unsigned int color;                     /* 0x28 */
    VEC3 light;                             /* 0x2C */
} FireSmokeConfig;

typedef struct FIRESMOKETRAIL_SweptSphereEmitter {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float radiusStart;                      /* 0x18 */
    float radiusEnd;                        /* 0x1C */
    const FireSmokeConfig *config;          /* 0x20 */
    const void *motion;                     /* 0x24 */
} FIRESMOKETRAIL_SweptSphereEmitter;

typedef struct FireSmoke {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    float glow;                             /* 0x28 */
    float smoke;                            /* 0x2C */
    unsigned int uv;                        /* 0x30 */
    const void *motion;                     /* 0x34 */
} FireSmoke;

/* Two opposite texture corners, each packed as u | v << 16. */
typedef struct UVPair {
    unsigned int first;                     /* 0x00 */
    unsigned int second;                    /* 0x04 */
} UVPair;

typedef struct UVTable {
    UVPair pair[8];
} UVTable;

typedef struct TrailConfig {
    char pad_0[0x20];
    float gravity;                          /* 0x20 */
    float length;                           /* 0x24 */
} TrailConfig;

typedef struct TrailSpark {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    const TrailConfig *config;              /* 0x28 */
} TrailSpark;

extern FireSmoke *PAR_Emit__FPiii(int *count, int index, int wanted);

/* Copies the eight pairs of a table at once. */
static __inline__ void CopyTable(void *to, const void *from)
{
    UVTable *table = to;
    const UVTable *cells = from;

    *table = *cells;
}

static __inline__ float Clamp(float x, float lo, float hi)
{
    float low = x + lo + fabsf(lo - x);
    return (low + hi - fabsf(hi - low)) * 0.25f;
}

void FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(int index,
    const FIRESMOKETRAIL_SweptSphereEmitter *emitter, int count, float time, float timeStep),
    *FIRESMOKETRAIL_DrawSparks(void *data, int unused, PAR_Group *group, const RenderContext *context);

void FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(int index,
    const FIRESMOKETRAIL_SweptSphereEmitter *emitter, int count, float time, float timeStep)
{
    UVPair first[8];
    int width, height;
    int emitted;
    const FireSmokeConfig *config = emitter->config;
    float radiusMin = emitter->radiusStart;
    float radiusRange = (emitter->radiusEnd - emitter->radiusStart) * (1.0f / 2147483648.0f);
    float sizeMin = config->sizeMin;
    float sizeRange = (config->sizeMax - config->sizeMin) * (1.0f / 2147483648.0f);
    float lifeMin = config->lifeMin;
    float lifeRange = (config->lifeMax - config->lifeMin) * (1.0f / 2147483648.0f);
    float speedMin = config->speedMin;
    float speedRange = (config->speedMax - config->speedMin) * (1.0f / 2147483648.0f);
    float darkRange = (0.0f - config->darkest) * (1.0f / 2147483648.0f);
    unsigned int w, h, halfW, halfH;

    DRAW_GetTextureSize__FPiT0i(&width, &height, PAR_GetSystemMaterial__Fi(index) >> 20);
    w = width;
    h = height << 16;
    halfW = w >> 1;
    halfH = h >> 1;
    {
        UVPair firstCells[8] = {{0, halfW | halfH}, {halfH, halfW}, {halfW, halfH}, {halfW | halfH, 0},
            {halfW, w | halfH}, {halfW | halfH, w}, {w, halfW | halfH}, {w | halfH, halfW}};
        UVPair second[8];

        CopyTable(first, firstCells);
        {
            UVPair secondCells[8] = {{halfH, halfW | h}, {h, halfW | halfH}, {halfW | halfH, h}, {halfW | h, halfH},
                {halfW | halfH, w | h}, {halfW | h, w | halfH}, {w | halfH, halfW | h}, {w | h, halfW | halfH}};

            CopyTable(second, secondCells);
            {
                float startX = emitter->start.x;
                float startY = emitter->start.y;
                float startZ = emitter->start.z;
                float sweepX = emitter->end.x - startX;
                float sweepY = emitter->end.y - startY;
                float sweepZ = emitter->end.z - startZ;
                float lightX, lightY, lightZ, opacity, ambient, diffuse, seed;
                unsigned int color;

                lightX = config->light.x;
                lightY = config->light.y;
                lightZ = config->light.z;
                color = config->color;
                opacity = config->opacity;
                ambient = config->ambient;
                diffuse = config->diffuse;
                seed = rand();

                while (count > 0) {
                    FireSmoke *puffs = PAR_Emit__FPiii(&emitted, index, count);
                    FireSmoke *p;
                    FireSmoke *last;

                    if (emitted == 0) {
                        break;
                    }
                    last = puffs + emitted;
                    for (p = puffs; p != last; p++) {
                        float r0 = rand();
                        float r1 = rand();
                        float r2 = rand();
                        float r3 = rand();
                        float r4 = rand();
                        float r5 = rand();
                        float next = rand();
                        float radius, size, life, speed, shade, z, angle, cosine, sine, ring, x, y, rate;
                        float glow, smoke, light, px, py, pz, vx, vy, vz;
                        unsigned int uv;
                        int cell;
                        const UVPair *a, *b;

                        z = r4 * (2.0f * (1.0f / 2147483648.0f)) + -1.0f;
                        angle = r5 * (6.2831855f * (1.0f / 2147483648.0f)) + -3.1415927f;
                        cell = (int)(next * (64.0f * (1.0f / 2147483648.0f))) & 0x3F;
                        radius = radiusMin + radiusRange * seed;
                        seed = next;
                        size = sizeMin + sizeRange * r0;
                        life = lifeMin + lifeRange * r1;
                        speed = speedMin + speedRange * r2;
                        shade = darkRange * r3 + 1.0f;
                        cosine = cosf(angle);
                        sine = sqrtf(1.0f - cosine * cosine);
                        if (angle < 0.0f) {
                            sine = -sine;
                        }
                        ring = sqrtf(1.0f - z * z);
                        x = cosine * ring;
                        y = sine * ring;
                        rate = 1.0f / life;
                        smoke = opacity * 255.9f * shade;
                        light = (ambient + diffuse * -(lightX * x + lightY * y + lightZ * z)) * shade;
                        glow = Clamp(light, 0.0f, 2.0f) * 255.9f;
                        px = startX + sweepX * time + x * radius;
                        py = startY + sweepY * time + y * radius;
                        pz = startZ + sweepZ * time + z * radius;
                        vx = x * speed;
                        vy = y * speed;
                        vz = z * speed;
                        p->life = 1.0f - time * rate;
                        p->rate = rate;
                        SetVec3(&p->pos, px, py, pz);
                        SetVec3(&p->vel, vx, vy, vz);
                        p->size = size;
                        p->color = color;
                        smoke -= glow;
                        p->glow = glow;
                        p->smoke = smoke;
                        time += timeStep;
                        a = &first[cell & 7];
                        b = &second[cell >> 3];
                        uv = a->first;
                        uv |= a->second << 2;
                        uv |= b->first << 4;
                        uv |= b->second << 6;
                        p->uv = uv;
                        p->motion = emitter->motion;
                    }
                    count -= emitted;
                }
            }
        }
    }
}

static void *FIRESMOKETRAIL_DrawSparks(void *data, int unused, PAR_Group *group, const RenderContext *context)
{
    ParBlock *block;
    const Camera *camera;
    float axisXx, axisXy, axisXz, axisYx, axisYy, axisYz, eyeX, eyeY, eyeZ;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;

    BeginDrop(80.0f);
    camera = context->camera;
    axisXx = camera->axisX.x;
    axisXy = camera->axisX.y;
    axisXz = camera->axisX.z;
    axisYx = camera->axisY.x;
    axisYy = camera->axisY.y;
    axisYz = camera->axisY.z;
    eyeX = camera->eye.x;
    eyeY = camera->eye.y;
    eyeZ = camera->eye.z;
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
    for (block = group->next; block != group; block = block->next) {
        TrailSpark *p = (TrailSpark *)block->data + block->start;
        TrailSpark *last = p + block->count;

        do {
            float life = p->life;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const TrailConfig *config = p->config;
                float x, y, z, velX, velY, velZ, toX, toY, toZ, crossX, crossY, crossZ;
                float width, lengthSq, invDistance, crossLength, invLength, sine, cosine, height, angle;
                float screenX, screenY, w, inv, halfW, halfH, cardX, cardY, left, top, turnX, turnY, sideX, sideY;
                unsigned int color;

                p->life = life - p->rate;
                velX = p->vel.x;
                velY = p->vel.y;
                velZ = p->vel.z;
                velY -= config->gravity;
                x = p->pos.x + velX;
                y = p->pos.y + velY;
                z = p->pos.z + velZ;
                SetVec3(&p->pos, x, y, z);
                p->vel.y = velY;
                toZ = z - eyeZ;
                toX = x - eyeX;
                toY = y - eyeY;
                crossX = toY * velZ - toZ * velY;
                crossY = toZ * velX - toX * velZ;
                crossZ = toX * velY - toY * velX;
                lengthSq = crossX * crossX + crossY * crossY + crossZ * crossZ;
                width = p->width * life;
                if (lengthSq < 0.0009765625f) {
                    goto next;
                }
                invDistance = 1.0f / sqrtf(toX * toX + toY * toY + toZ * toZ);
                crossLength = sqrtf(lengthSq);
                invLength = 1.0f / crossLength;
                cosine = invLength * (crossX * axisXx + crossY * axisXy + crossZ * axisXz);
                sine = invLength * (crossX * axisYx + crossY * axisYy + crossZ * axisYz);
                height = crossLength * invDistance * config->length;
                do {
                    screenX = x * m00 + y * m10 + z * m20 + m30;
                    screenY = x * m01 + y * m11 + z * m21 + m31;
                    w = x * m03 + y * m13 + z * m23 + m33;
                    if (w < 0.1f) {
                        goto next;
                    }
                    inv = 1.0f / w;
                    halfW = width * inv;
                    halfH = height * inv;
                    cardX = screenX * inv;
                    cardY = screenY * inv;
                    turnX = cosine * (scaleX * halfW);
                    turnY = sine * (scaleY * halfW);
                    sideX = sine * (scaleX * halfH);
                    sideY = cosine * (scaleY * halfH);
                    left = fabsf(cardX) - fabsf(turnX) - fabsf(sideX);
                    top = fabsf(cardY) - fabsf(turnY) - fabsf(sideY);
                    if (limitX < left || limitY < top) {
                        goto next;
                    }
                } while (0);
                color = p->color;
                color = (color & 0xFFFFFF) | 0xFF000000;
                angle = atan2f(sine, cosine);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &p->pos,
                    PAR_GetSystemMaterial__Fi(group->material), width, height, color, angle, 0,
                    0.0f, 1.0f, 0.0f, 1.0f);
next:
                p++;
            }
        } while (p != last);
        block->count = last - ((TrailSpark *)block->data + block->start);
    }
    EndDrop(_14DrawObjManager$s_singletonInstance.instance);
    return 0;
}
