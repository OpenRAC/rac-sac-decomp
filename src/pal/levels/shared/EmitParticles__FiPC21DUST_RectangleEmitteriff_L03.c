/* EmitParticles__FiPC21DUST_RectangleEmitteriff -- 3300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits dust particles along the outline of a rectangle, and updates and draws
 * the neighbouring group of rotating dust cards.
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
    char pad_40[0x8C];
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
extern float sinf(float x);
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

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void VEC_ScaleTo(VEC3 *dst, const VEC3 *src, float scale)
{
    dst->x = scale * src->x;
    dst->y = scale * src->y;
    dst->z = scale * src->z;
}

static __inline__ void VEC_AddTo(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* Lets the draw object pool drop part of the objects while particles are drawn. */
static __inline__ void BeginDrop(DrawObjManager *mgr, float rate)
{
    mgr->dropObjs = 1;
    mgr->dropRate = rate;
}

typedef struct DUST_Config {
    float size0, size1;                     /* 0x00 */
    float start0, start1;                   /* 0x08 */
    float life0, life1;                     /* 0x10 */
    float speed0, speed1;                   /* 0x18 */
    float drag;                             /* 0x20 */
    float spin;                             /* 0x24 */
    unsigned int color;                     /* 0x28 */
    float scale0, scale1;                   /* 0x2C */
    unsigned char scaleBoth;                /* 0x34 */
} DUST_Config;

typedef struct DUST_RectangleEmitter {
    VEC3 axisX;                             /* 0x00 */
    float lengthX;                          /* 0x0C */
    VEC3 axisY;                             /* 0x10 */
    float lengthY;                          /* 0x1C */
    VEC3 up;                                /* 0x20 */
    VEC3 center;                            /* 0x2C */
    float angle0, angle1;                   /* 0x38 */
    const DUST_Config *config;              /* 0x40 */
} DUST_RectangleEmitter;

typedef struct DUST_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float drag;                             /* 0x24 */
    float size;                             /* 0x28 */
    float growth;                           /* 0x2C */
    float cosine, sine;                     /* 0x30 */
    float spinCosine, spinSine;             /* 0x38 */
    float alpha;                            /* 0x40 */
    float scaleX;                           /* 0x44 */
    float scaleY;                           /* 0x48 */
    int state;                              /* 0x4C */
} DUST_Particle;

extern DUST_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

typedef struct SMOKE_Particle {
    unsigned int color;                     /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 vel;                               /* 0x10 */
    float time;                             /* 0x1C */
    float rate;                             /* 0x20 */
    float angle;                            /* 0x24 */
    float size0;                            /* 0x28 */
    float size1;                            /* 0x2C */
    float gravity;                          /* 0x30 */
    float unused34;                         /* 0x34 */
    float drag;                             /* 0x38 */
    float delay;                            /* 0x3C */
    int alpha;                              /* 0x40 */
    float lift;                             /* 0x44 */
} SMOKE_Particle;

void EmitParticles__FiPC21DUST_RectangleEmitteriff(int system, const DUST_RectangleEmitter *e, int wanted, float age, float step)
{
    int count;
    VEC3 pos;
    VEC3 vel;
    float sideX = e->lengthX + e->lengthX;
    float edgeMin = -sideX;
    float edgeRange = (sideX + sideX + (e->lengthY + e->lengthY)) * 4.656613e-10f;
    float sizeMin = e->config->size0;
    float sizeRange = (e->config->size1 - sizeMin) * 4.656613e-10f;
    float startMin = e->config->start0;
    float startRange = (e->config->start1 - startMin) * 4.656613e-10f;
    float lifeMin = e->config->life0;
    float lifeRange = (e->config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = e->config->speed0;
    float speedRange = (e->config->speed1 - speedMin) * 4.656613e-10f;
    float spinMin = -e->config->spin;
    float spinRange = (e->config->spin + e->config->spin) * 4.656613e-10f;
    float scaleMin = e->config->scale0;
    float scaleRange = (e->config->scale1 - scaleMin) * 4.656613e-10f;
    float angleMin = e->angle0;
    float angleRange = (e->angle1 - angleMin) * 4.656613e-10f;
    unsigned int color = e->config->color & 0xFFFFFF;
    float alpha = (float)((e->config->color >> 24) & 0xFF) + 0.9f;
    float drag = e->config->drag;
    unsigned char scaleBoth = e->config->scaleBoth;
    float lengthX = e->lengthX;
    float lengthY = e->lengthY;
    const VEC3 *axisX = &e->axisX;
    const VEC3 *axisY = &e->axisY;
    const VEC3 *up = &e->up;
    const VEC3 *center = &e->center;
    float time = age;
    DUST_Particle *parts;
    DUST_Particle *p;
    DUST_Particle *end;

    // func_L03_16A120, the renderer that follows, belongs to the same unit.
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
            float spinRand = rand();
            float turnRand = rand();
            float scaleRand = rand();
            float edgeRand = rand();
            float angleRand = rand();
            float size = sizeMin + sizeRange * sizeRand;
            float start = startMin + startRange * startRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float spin = spinMin + spinRange * spinRand;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float scale = scaleMin + scaleRange * scaleRand;
            float edge = edgeMin + edgeRange * edgeRand;
            float angle = angleMin + angleRange * angleRand;
            float cosine = cosf(angle);
            float sine = SineOf(angle, cosine);
            float rate;
            float turnCosine, turnSine, spinCosine, spinSine;

            if (edge > sideX) {
                edge -= sideX + lengthY;
                pos.x = center->x + axisY->x * edge + axisX->x * lengthX;
                pos.y = center->y + axisY->y * edge + axisX->y * lengthX;
                pos.z = center->z + axisY->z * edge + axisX->z * lengthX;
                vel.x = cosine * axisX->x;
                vel.y = cosine * axisX->y;
                vel.z = cosine * axisX->z;
            } else {
                float sign = 1.0f;
                float x, y, z, offset;

                if (edge < 0.0f) {
                    edge = -edge;
                    sign = -1.0f;
                }
                edge -= lengthX;
                offset = lengthY * sign;
                x = center->x + axisY->x * offset;
                y = center->y + axisY->y * offset;
                z = center->z + axisY->z * offset;
                pos.x = x + axisX->x * edge;
                pos.y = y + axisX->y * edge;
                pos.z = z + axisX->z * edge;
                vel.x = cosine * sign * axisY->x;
                vel.y = cosine * sign * axisY->y;
                vel.z = cosine * sign * axisY->z;
            }
            vel.x += up->x * sine;
            vel.y += up->y * sine;
            vel.z += up->z * sine;
            rate = 1.0f / life;
            turnCosine = cosf(turn);
            turnSine = SineOf(turn, turnCosine);
            p->cosine = turnCosine;
            p->sine = turnSine;
            spinCosine = cosf(spin);
            spinSine = SineOf(spin, spinCosine);
            p->spinSine = spinSine;
            p->spinCosine = spinCosine;
            VEC_CopyTo(&p->pos, &pos);
            VEC_ScaleTo(&p->vel, &vel, speed);
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->drag = drag;
            p->color = color;
            p->size = start;
            p->growth = size - start;
            p->alpha = alpha;
            p->scaleX = scale;
            p->state = 0;
            p->scaleY = scaleBoth ? scale : 1.0f;
            time += step;
        }
        wanted -= count;
    }
}

static int func_L03_16A120(const void *unused0, int unused1, PAR_Block *group, PAR_DrawContext *context)
{
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    ViewInfo *view;
    PAR_Block *block;

    BeginDrop(_14DrawObjManager$s_singletonInstance.instance, 75.0f);
    view = context->view;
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
        SMOKE_Particle *begin = (SMOKE_Particle *)block->parts + block->first;
        SMOKE_Particle *end = begin + block->count;
        SMOKE_Particle *p = begin;

        do {
            float time, size, drag, x, y, w, inv, scale, screenX, screenY, edgeX, edgeY, sizeX, sizeY, x0, y0, x1, y1;
            unsigned int color;
            VEC3 *vel;

            time = p->time;
            if (time >= 1.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                    goto check;
                }
                do {
                    end--;
                    *p = *end;
                    goto check;
                } while (0);
            }
            p->time = time + p->rate;
            if (p->time > 1.0f) {
                p->time = 1.0f;
            }
            if (p->time < p->delay) {
                goto next;
            }
            if (p->delay > 0.0f) {
                p->time = 0.0f;
                p->delay = -1.0f;
            }
            vel = &p->vel;
            drag = p->drag;
            vel->x *= drag;
            vel->z *= drag;
            if (p->time <= 0.33f) {
                vel->y += p->lift;
            } else {
                vel->y -= p->gravity;
            }
            VEC_AddTo(&p->pos, &p->pos, vel);
            size = (p->size1 - p->size0) * p->time + p->size0;
            color = (p->color & 0xFFFFFF) | (((int)((float)-p->alpha * p->time) + p->alpha) << 24);
            do {
                x = p->pos.x * m00 + p->pos.y * m10 + p->pos.z * m20 + m30;
                y = p->pos.x * m01 + p->pos.y * m11 + p->pos.z * m21 + m31;
                w = p->pos.x * m03 + p->pos.y * m13 + p->pos.z * m23 + m33;
                if (w < 0.1f) {
                    goto next;
                }
                inv = 1.0f / w;
                scale = size * inv;
                screenY = y * inv;
                screenX = x * inv;
                sizeX = scaleX * scale;
                x0 = cosf(p->angle) * sizeX;
                sizeY = scaleY * scale;
                y0 = sinf(p->angle) * sizeY;
                x1 = sinf(p->angle) * sizeX;
                y1 = cosf(p->angle) * sizeY;
                edgeX = fabsf(screenX) - fabsf(x0) - fabsf(x1);
                edgeY = fabsf(screenY) - fabsf(y0) - fabsf(y1);
                if (edgeX > limitX || edgeY > limitY) {
                    goto next;
                }
            } while (0);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &p->pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosf(p->angle), sinf(p->angle), 0,
                0.0f, 1.0f, 0.0f, 1.0f);
        next:
            p++;
        check:;
        } while (p != end);
        block->count = end - begin;
        block->first = begin - (SMOKE_Particle *)block->parts;
    }
    _14DrawObjManager$s_singletonInstance.instance->dropObjs = 0;
    return 0;
}
