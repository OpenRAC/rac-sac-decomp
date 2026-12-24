/* GENPAR_FireBaseEmit__FiPC21GENPAR_FireBaseConfigPC18GENPAR_PointVolumePC4VEC3T3iff -- 2636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the flames at the base of a fire: each particle starts at the point of
 * the volume, keeps the two axes of its card and takes a random colour between the
 * two colours of the configuration. The second routine moves the particles of the
 * system declared next and writes their rotated sprites. The original also calls rand() once before the
 * loop without using the result, and writes the first and last corners of each sprite
 * twice.
 *
 * Adapted from rac-sac-decomp src/levels/08_snowboard/GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff_L08.c.
 */

typedef struct { float x, y, z; } VEC3;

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

extern int rand(void);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

static __inline__ void SetSpriteVertex(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        v->uv = uv;
        v->color = color;
        v->x = x;
        v->y = y;
        v->z = z;
    } while (0);
}

/* The view values that the drawing loop keeps in local variables. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]


/* Projects a rotated card on the screen and computes its corners; jumps to the label when it is behind the camera or off the screen. */
#define PROJECT_CARD(px, py, pz, cosA, sinA, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float z = px * m02 + py * m12 + pz * m22 + m32; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, screenZ, halfW, halfH, nearX, nearY; \
        float relX, relY, relZ; \
        float cosW, sinW, cosH, sinH; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        relX = x * inv; \
        relY = y * inv; \
        relZ = z * inv; \
        scaled = size * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        cosW = cosA * halfW; \
        sinW = sinA * halfW; \
        sinH = sinA * halfH; \
        cosH = cosA * halfH; \
        screenX = centerX + relX; \
        screenY = centerY + relY; \
        screenZ = centerZ + relZ; \
        nearX = fabsf(relX) - fabsf(cosW) - fabsf(sinW); \
        nearY = fabsf(relY) - fabsf(sinH) - fabsf(cosH); \
        x0 = (int)(screenX - cosW - sinW); \
        y0 = (int)(screenY - sinH + cosH); \
        x1 = (int)(screenX - cosW + sinW); \
        y1 = (int)(screenY - sinH - cosH); \
        x2 = (int)(screenX + cosW - sinW); \
        y2 = (int)(screenY + sinH + cosH); \
        x3 = (int)(screenX + cosW + sinW); \
        y3 = (int)(screenY + sinH - cosH); \
        depth = (int)screenZ; \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

/* Packs four float channels into one colour. */
static __inline__ unsigned int PackColor(float r, float g, float b, float a)
{
    unsigned int color = (int)a << 24;

    color |= (int)b << 16;
    color |= (int)g << 8;
    color |= (int)r;
    return color;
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

typedef struct GENPAR_FireBaseConfig {
    float minLife;                          /* 0x00 */
    float maxLife;                          /* 0x04 */
    float minScale;                         /* 0x08 */
    float maxScale;                         /* 0x0C */
    char pad_10[4];
    unsigned int minColor;                  /* 0x14 */
    unsigned int maxColor;                  /* 0x18 */
    float lifeScale;                        /* 0x1C */
    float scaleScale;                       /* 0x20 */
} GENPAR_FireBaseConfig;

typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

typedef struct FireBaseParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_FireBaseConfig *config;    /* 0x10 */
    VEC3 right;                             /* 0x14 */
    VEC3 up;                                /* 0x20 */
    float decay;                            /* 0x2C */
    unsigned int color;                     /* 0x30 */
    float scale;                            /* 0x34 */
} FireBaseParticle;

void GENPAR_FireBaseEmit__FiPC21GENPAR_FireBaseConfigPC18GENPAR_PointVolumePC4VEC3T3iff(int system, const GENPAR_FireBaseConfig *config, const GENPAR_PointVolume *volume, const VEC3 *right, const VEC3 *up, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minScale = config->minScale;
    float scaleScale = config->scaleScale;
    float red = (float)(config->minColor & 0xFFu);
    float green = (float)((config->minColor >> 8) & 0xFFu);
    float blue = (float)((config->minColor >> 16) & 0xFFu);
    float alpha = (float)((config->minColor >> 24) & 0xFFu);
    float redEnd = (float)(config->maxColor & 0xFFu);
    float greenEnd = (float)((config->maxColor >> 8) & 0xFFu);
    float blueEnd = (float)((config->maxColor >> 16) & 0xFFu);
    float alphaEnd = (float)((config->maxColor >> 24) & 0xFFu);
    float redScale = (redEnd - red) * 4.656613e-10f;
    float greenScale = (greenEnd - green) * 4.656613e-10f;
    float blueScale = (blueEnd - blue) * 4.656613e-10f;
    float alphaScale = (alphaEnd - alpha) * 4.656613e-10f;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        FireBaseParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        FireBaseParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, lifetime, decay, r, g, b, a;

            age = 1.0f - start;
            random = (float)rand();
            lifetime = minLife + lifeScale * random;
            decay = 1.0f / lifetime;
            p->decay = decay;
            random = (float)rand();
            SetVec3(&p->pos, centerX, centerY, centerZ);
            p->scale = minScale + scaleScale * random;
            start += timeStep;
            random = (float)rand();
            r = red + random * redScale;
            random = (float)rand();
            g = green + random * greenScale;
            random = (float)rand();
            b = blue + random * blueScale;
            random = (float)rand();
            a = alpha + random * alphaScale;
            p->config = config;
            p->color = PackColor(r, g, b, a);
            p->life = 1.0f - age * decay;
            p->right = *right;
            p->up = *up;
        }
        wanted -= count;
    }
}

typedef struct FlameConfig {
    char pad_00[0x14];
    float size;                             /* 0x14 */
    char pad_18[0x20];
    float fadeRate;                         /* 0x38 */
    char pad_3C[4];
    float alpha;                            /* 0x40 */
} FlameConfig;

typedef struct FlameParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const FlameConfig *config;              /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
    unsigned int color;                     /* 0x34 */
} FlameParticle;

static int func_L03_1767F0(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = vertices;
    SpriteVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int width = context->width;
    unsigned int height = context->height << 16;
    unsigned int size = width | height;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        FlameParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 6) {
            node->count = (vertexEnd - v) / 6;
            if (node->count == 0)
                continue;
        }
        p = (FlameParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const FlameConfig *config = p->config;
            float life = p->life - p->decay;
            float fade, px, py, pz, half, c, s, ds, dc, cosA, sinA;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            px = p->pos.x + p->velocity.x;
            py = p->pos.y + p->velocity.y;
            pz = p->pos.z + p->velocity.z;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            fade = MinFloat(1.0f, config->fadeRate * life);
            half = config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            PROJECT_CARD(px, py, pz, cosA, sinA, half, next);
            color = (p->color & 0xFFFFFF) | ((int)(config->alpha * fade) << 24);
            do {
                SetSpriteVertex(&v[0], 0, color, x0, y0, depth);
                SetSpriteVertex(&v[1], 0, color, x0, y0, depth);
                SetSpriteVertex(&v[2], height, color, x1, y1, depth);
                SetSpriteVertex(&v[3], width, color, x2, y2, depth);
                SetSpriteVertex(&v[4], size, color, x3, y3, depth);
                SetSpriteVertex(&v[5], size, color, x3, y3, depth);
            } while (0);
            v += 6;
next:
            p++;
        } while (p != end);
        node->count = end - ((FlameParticle *)node->data + node->first);
    }
    return v - vertices;
}
