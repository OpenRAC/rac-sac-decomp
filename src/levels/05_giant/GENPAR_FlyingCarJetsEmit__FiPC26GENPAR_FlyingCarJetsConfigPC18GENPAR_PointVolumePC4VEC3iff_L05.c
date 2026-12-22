/* GENPAR_FlyingCarJetsEmit__FiPC26GENPAR_FlyingCarJetsConfigPC18GENPAR_PointVolumePC4VEC3iff -- 2744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the flames that leave the jets of a flying car: each particle starts at the point of the volume, follows the given
 * velocity, turns at a random speed and takes a random colour between the two colours of the configuration. Then comes the
 * routine that moves and draws the particle system declared next.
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

/* The point emitters start from. */
typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

extern float floorf(float value);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

/* A flat sprite is given by two corners. The first one is the origin of the texture. */
static __inline__ void SetFirstCorner(SpriteVertex *v, int x, int y, int z, unsigned int color)
{
    do {
        v->uv = 0;
        v->x = x;
        v->y = y;
        v->z = z;
        v->color = color;
    } while (0);
}

static __inline__ void SetLastCorner(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        v->uv = uv;
        v->color = color;
        v->x = x;
        v->y = y;
        v->z = z;
    } while (0);
}

/* The same with the screen center and the depth column, for the systems that write their sprites themselves. */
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


/* Adds one more channel to a packed color. */
static __inline__ unsigned int AddChannel(unsigned int color, unsigned int channel)
{
    return color | channel;
}

/* The color with another alpha. */
static __inline__ unsigned int WithAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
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

typedef struct GENPAR_FlyingCarJetsConfig {
    float lifetime;                         /* 0x00 */
    float pad_04;
    float size;                             /* 0x08 */
    char pad_0C[8];
    unsigned int colorLow;                  /* 0x14 */
    unsigned int colorHigh;                 /* 0x18 */
    char pad_1C[8];
    float spin;                             /* 0x24 */
    char pad_28[8];
    float lifetimeStep;                     /* 0x30 */
    float sizeStep;                         /* 0x34 */
    char pad_38[0xC];
    float spinStep;                         /* 0x44 */
} GENPAR_FlyingCarJetsConfig;

typedef struct FlyingCarJetsParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_FlyingCarJetsConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA;                             /* 0x24 */
    float sinA;                             /* 0x28 */
    float cosStep;                          /* 0x2C */
    float sinStep;                          /* 0x30 */
    int color;                              /* 0x34 */
} FlyingCarJetsParticle;

void GENPAR_FlyingCarJetsEmit__FiPC26GENPAR_FlyingCarJetsConfigPC18GENPAR_PointVolumePC4VEC3iff(int system,
    const GENPAR_FlyingCarJetsConfig *config, const GENPAR_PointVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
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
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float now = time;
    int count;

    rand();
    while (wanted > 0) {
        FlyingCarJetsParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        FlyingCarJetsParticle *end;
        FlyingCarJetsParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            VEC3 *v = &p->velocity;
            float r, decay, scale, age, vx, vy, vz, x, y, z;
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
typedef struct PadGlowConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
} PadGlowConfig;

typedef struct PadGlowParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const PadGlowConfig *config;        /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    unsigned int color;                     /* 0x24 */
    float scale;                            /* 0x28 */
} PadGlowParticle;

static int func_L05_0F0830(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = vertices;
    SpriteVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int size = context->width | (context->height << 16);
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        PadGlowParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 2) {
            node->count = (vertexEnd - v) / 2;
            if (node->count == 0)
                continue;
        }
        p = (PadGlowParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const PadGlowConfig *config = p->config;
            float life = p->life - p->decay;
            float vx, vy, vz, px, py, pz, half;
            float relX, relY, relZ;
            int left, top, right, bottom, depth;
            unsigned int color;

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
            half = config->size;
            half *= p->scale;
            do {
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                relX = x * inv;
                relY = y * inv;
                relZ = z * inv;
                scaled = half * inv;
                halfW = scaleX * scaled;
                halfH = scaleY * scaled;
                screenX = centerX + relX;
                screenY = centerY + relY;
                left = (int)(screenX - halfW);
                top = (int)(screenY - halfH);
                right = (int)(screenX + halfW);
                bottom = (int)(screenY + halfH);
                depth = (int)(centerZ + relZ);
                nearX = fabsf(relX) - halfW;
                nearY = fabsf(relY) - halfH;
                if (limitX < nearX || limitY < nearY)
                    goto next;
            } while (0);
            color = WithAlpha(p->color, (int)((float)((p->color >> 24) & 0xFF) * life));
            SetFirstCorner(&v[0], left, top, depth, color);
            do {
                SetLastCorner(&v[1], size, color, right, bottom, depth);
            } while (0);
            v += 2;
next:
            p++;
        } while (p != end);
        node->count = end - ((PadGlowParticle *)node->data + node->first);
    }
    return v - vertices;
}
