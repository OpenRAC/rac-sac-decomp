/* GENPAR_GiantClankPadEmit__FiPC26GENPAR_GiantClankPadConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff -- 2776 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the glow of the giant pad over a flat ring. Each one follows the velocity of the caller, rises at a random speed and has a random colour between the two ends of the configuration. The second routine updates and draws the particles of the system declared next in the module.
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

extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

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


static __inline__ unsigned int PackColor(float red, float green, float blue, float alpha)
{
    unsigned int color = (int)alpha << 24;

    color |= (int)blue << 16;
    color |= (int)green << 8;
    color |= (int)red;
    return color;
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

typedef struct GENPAR_GiantClankPadConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSize;                          /* 0x08 */
    char pad_0C[0x8];
    unsigned int minColor;                  /* 0x14 */
    unsigned int maxColor;                  /* 0x18 */
    float minSpeed;                         /* 0x1C */
    char pad_20[0x4];
    float lifeScale;                        /* 0x24 */
    float sizeScale;                        /* 0x28 */
    char pad_2C[0x8];
    float speedScale;                       /* 0x34 */
} GENPAR_GiantClankPadConfig;

typedef struct GENPAR_CircleXZUniformVolume {
    VEC3 center;                            /* 0x00 */
    float minRadiusSquared;                 /* 0x0C */
    float maxRadiusSquared;                 /* 0x10 */
    float radiusScale;                      /* 0x14 */
} GENPAR_CircleXZUniformVolume;

typedef struct GiantClankPadParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_GiantClankPadConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    unsigned int color;                     /* 0x24 */
    float size;                             /* 0x28 */
} GiantClankPadParticle;

void GENPAR_GiantClankPadEmit__FiPC26GENPAR_GiantClankPadConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(int system, const GENPAR_GiantClankPadConfig *config, const GENPAR_CircleXZUniformVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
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
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float minRadius = volume->minRadiusSquared;
    float radiusScale = volume->radiusScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        GiantClankPadParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        GiantClankPadParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, size;
            float posX, posY, posZ, velX, velY, velZ;
            float radius, angle, cosAngle, sinAngle;
            float r, g, b, a;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + velX * age;
            posY = centerY + velY * age;
            posZ = centerZ + velZ * age;
            random = (float)rand();
            radius = sqrtf(minRadius + radiusScale * random);
            rand();
            random = (float)rand();
            angle = random * 2.9258362e-09f + -3.1415927f;
            cosAngle = cosf(angle);
            sinAngle = SinFromCos(angle, cosAngle);
            posX += cosAngle * radius;
            posZ += sinAngle * radius;
            random = (float)rand();
            velY += minSpeed + speedScale * random;
            p->size = size;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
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
        }
        wanted -= count;
    }
}

typedef struct PuffConfig {
    char pad_00[0x8];
    float size;                             /* 0x08 */
    char pad_0C[0xC];
    float decay;                            /* 0x18 */
    float growth;                           /* 0x1C */
    unsigned int color;                     /* 0x20 */
    float alpha;                            /* 0x24 */
} PuffConfig;

typedef struct PuffParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const PuffConfig *config;               /* 0x10 */
    float cosA, sinA;                       /* 0x14 */
    float cosStep, sinStep;                 /* 0x1C */
} PuffParticle;

static int func_L05_0F13B0(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    unsigned int width, height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    view = context->render;
    width = context->width;
    height = context->height;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        PuffParticle *p = (PuffParticle *)node->data + node->first;
        PuffParticle *end = p + node->count;

        do {
            const PuffConfig *config = p->config;
            float life = p->life - config->decay;
            float px, py, pz;
            float c, s, ds, dc, cosA, sinA;
            float half;
            unsigned int color;
            VEC3 pos;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            px = p->pos.x;
            py = p->pos.y;
            pz = p->pos.z;
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = config->size + config->growth * life;
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, half, next);
            color = config->color | ((int)(config->alpha * life) << 24);
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
next:
            p++;
        } while (p != end);
        node->count = end - ((PuffParticle *)node->data + node->first);
    }
    return 0;
}
