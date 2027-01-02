/* EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff -- 2668 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits pesticide particles from one point inside a cone around the vertical
 * axis; every particle gets a random life, speed, size, angle and spin. The
 * second routine updates and draws a neighbouring group of rotating cards.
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
    DrawVert vert[0x800];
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

/* Particle groups: the header is the head of the ring of blocks. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10, in the group header only */
} PAR_Block;

typedef struct PAR_DrawContext {
    const void *view;                       /* 0x00 */
    unsigned short tilesX;                  /* 0x04 */
    unsigned short tilesY;                  /* 0x06 */
} PAR_DrawContext;

extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float cosine, float sine, int flags,
    float u0, float u1, float v0, float v1);

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void VEC_Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

typedef struct PESTICIDE_Config {
    float size0, size1;                     /* 0x00 */
    float start0, start1;                   /* 0x08 */
    float fadeTime;                         /* 0x10 */
    float growTime;                         /* 0x14 */
    float field_18;                         /* 0x18 */
    float life0, life1;                     /* 0x1C */
    float speed0, speed1;                   /* 0x24 */
    float field_2C;                         /* 0x2C */
    float spin0, spin1;                     /* 0x30 */
    float turn0, turn1;                     /* 0x38 */
    unsigned int color;                     /* 0x40 */
    float scale0, scale1;                   /* 0x44 */
    float field_4C;                         /* 0x4C */
} PESTICIDE_Config;

typedef struct PESTICIDE_ConeUpEmitter {
    VEC3 center;                            /* 0x00 */
    float cosMin;                           /* 0x0C */
    float field_10;                         /* 0x10 */
    const PESTICIDE_Config *config;         /* 0x14 */
} PESTICIDE_ConeUpEmitter;

typedef struct PESTICIDE_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    float fadeStart;                        /* 0x08 */
    float grow;                             /* 0x0C */
    float growRate;                         /* 0x10 */
    float field_14;                         /* 0x14 */
    VEC3 pos;                               /* 0x18 */
    VEC3 vel;                               /* 0x24 */
    unsigned int color;                     /* 0x30 */
    float size;                             /* 0x34 */
    float growth;                           /* 0x38 */
    float field_3C;                         /* 0x3C */
    float spin;                             /* 0x40 */
    float cosine, sine;                     /* 0x44 */
    float scale;                            /* 0x4C */
    float field_50;                         /* 0x50 */
    float turn;                             /* 0x54 */
    float field_58;                         /* 0x58 */
    int pad_5C;
} PESTICIDE_Particle;

extern PESTICIDE_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

void EmitParticles__FiPC23PESTICIDE_ConeUpEmitteriff(int system, const PESTICIDE_ConeUpEmitter *e, int wanted, float age, float step)
{
    int count;
    float sizeMin = e->config->size0;
    float sizeRange = (e->config->size1 - sizeMin) * 4.656613e-10f;
    float startMin = e->config->start0;
    float startRange = (e->config->start1 - startMin) * 4.656613e-10f;
    float lifeMin = e->config->life0;
    float lifeRange = (e->config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    unsigned int color = e->config->color;
    float cosMin = e->cosMin;
    float cosRange = (1.0f - cosMin) * 4.656613e-10f;
    float turnMin = e->config->turn0;
    float turnRange = (e->config->turn1 - turnMin) * 4.656613e-10f;
    float spinMin = e->config->spin0;
    float spinRange = (e->config->spin1 - spinMin) * 4.656613e-10f;
    float scaleMin = e->config->scale0;
    float scaleRange = (e->config->scale1 - scaleMin) * 4.656613e-10f;
    float field2C = e->config->field_2C;
    float field4C = e->config->field_4C;
    float growRate = 1.0f / e->config->growTime;
    float field18 = e->config->field_18;
    float field10 = e->field_10;
    float fadeTime = e->config->fadeTime;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    PESTICIDE_Particle *parts;
    PESTICIDE_Particle *p;
    PESTICIDE_Particle *end;

    rand();
    while (wanted > 0) {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float sizeRand = rand();
            float startRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float coneRand = rand();
            float phiRand = rand();
            float spinRand = rand();
            float turnRand, scaleRand, signRand;
            float size, start, life, speed, cosTheta, sinTheta, phi, spin, angle, turn, scale;
            float cosPhi, sinPhi, cosine, sine, rate;
            float dirX, dirZ, x, y, z, velX, velY, velZ;

            rand();
            turnRand = rand();
            scaleRand = rand();
            signRand = rand();
            size = sizeMin + sizeRange * sizeRand;
            start = startMin + startRange * startRand;
            turn = turnMin + turnRange * turnRand;
            life = lifeMin + lifeRange * lifeRand;
            speed = speedMin + speedRange * speedRand;
            cosTheta = cosMin + cosRange * coneRand;
            phi = phiRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            spin = spinMin + spinRange * spinRand;
            angle = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            scale = scaleMin + scaleRange * scaleRand;
            if (signRand < 1073741824.0f) {
                spin = -spin;
                turn = -turn;
            }
            cosPhi = cosf(phi);
            sinPhi = SineOf(phi, cosPhi);
            sinTheta = sqrtf(1.0f - cosTheta * cosTheta);
            rate = 1.0f / life;
            dirX = cosPhi * sinTheta;
            dirZ = sinPhi * sinTheta;
            cosine = cosf(angle);
            sine = SineOf(angle, cosine);
            p->cosine = cosine;
            p->sine = sine;
            velX = dirX * speed;
            velY = cosTheta * speed;
            velZ = dirZ * speed;
            x = centerX + velX * time;
            y = centerY + velY * time;
            z = centerZ + velZ * time;
            VEC_Set(&p->pos, x, y, z);
            VEC_Set(&p->vel, velX, velY, velZ);
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->grow = 1.0f - time * growRate;
            p->scale = scale;
            p->spin = spin;
            p->turn = turn;
            p->field_3C = field2C;
            p->size = start;
            p->growth = size - start;
            p->color = color;
            p->fadeStart = 1.0f - fadeTime / life;
            p->growRate = growRate;
            p->field_50 = field4C;
            p->field_14 = field18;
            p->field_58 = field10;
            time += step;
        }
        wanted -= count;
    }
}

typedef struct CARD_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    int pad_20;
    float size;                             /* 0x24 */
    float growth;                           /* 0x28 */
    float cosine, sine;                     /* 0x2C */
    float spinCosine, spinSine;             /* 0x34 */
    float drag;                             /* 0x3C */
    float colorRange[4];                    /* 0x40 */
    unsigned char color[4];                 /* 0x50 */
} CARD_Particle;

/* The size of a tile sheet, packed in one word: columns, then rows. */
typedef unsigned int TileCount;

#define TILE_COLUMNS(tiles) ((tiles) & 0xFFFF)
#define TILE_ROWS(tiles) (((tiles) >> 16) & 0xFFFF)

/* Lets the draw object pool drop part of the objects while particles are drawn. */
static __inline__ void BeginDrop(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

/* Texture coordinates of the edges of a tile. */
#define TILE_U(context, column) ((float)(column) / (context)->tilesX)
#define TILE_V(context, row) ((float)(row) / (context)->tilesY)

/* Packs four channels into a colour, red in the high byte. */
static __inline__ unsigned int PackColor(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    unsigned int color = red << 24;

    color |= green << 16;
    color |= blue << 8;
    color |= alpha;
    return color;
}

/* Updates the cards of a group and draws them. */
static int DrawColorCards(const void *unused0, int unused1, PAR_Block *group, PAR_DrawContext *context)
{
    TileCount tiles;
    PAR_Block *block;

    BeginDrop(_14DrawObjManager$s_singletonInstance.instance, 80.0f);
    tiles = context->tilesX | (context->tilesY << 16);
    for (block = group->next; block != group; block = block->next) {
        CARD_Particle *begin = (CARD_Particle *)block->parts + block->first;
        CARD_Particle *end = begin + block->count;
        CARD_Particle *p = begin;

        do {
            float time, size, cosine, sine;
            float x, y, z, velX, velZ;
            unsigned int red, green, blue, alpha, color;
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
            p->time = time - p->rate;
            velX = p->vel.x * p->drag;
            velZ = p->vel.z * p->drag;
            x = p->pos.x + velX;
            y = p->pos.y + p->vel.y;
            z = p->pos.z + velZ;
            VEC_Set(&p->pos, x, y, z);
            p->vel.x = velX;
            p->vel.z = velZ;
            {
                float c = p->cosine, s = p->sine, ss = p->spinSine, sc = p->spinCosine;

                cosine = sc * c - ss * s;
                sine = sc * s + ss * c;
            }
            red = (unsigned int)((float)p->color[0] + p->colorRange[0] * time);
            green = (unsigned int)((float)p->color[1] + p->colorRange[1] * time);
            blue = (unsigned int)((float)p->color[2] + p->colorRange[2] * time);
            alpha = (unsigned int)((float)p->color[3] + p->colorRange[3] * time);
            color = PackColor(red, green, blue, alpha);
            p->cosine = cosine;
            p->sine = sine;
            size = p->size + time * p->growth;
            VEC_Set(&pos, x, y, z);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosine, sine, 0,
                TILE_U(context, 0), TILE_U(context, TILE_COLUMNS(tiles)),
                TILE_V(context, 0), TILE_V(context, TILE_ROWS(tiles)));
            p++;
        } while (p != end);
        block->count = end - begin;
        block->first = begin - (CARD_Particle *)block->parts;
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
