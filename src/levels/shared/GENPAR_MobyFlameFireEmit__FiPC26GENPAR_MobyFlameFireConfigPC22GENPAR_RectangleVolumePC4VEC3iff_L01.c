/* GENPAR_MobyFlameFireEmit__FiPC26GENPAR_MobyFlameFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff -- 3128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the flames of a burning moby: each particle starts anywhere in a rectangle, follows the given velocity plus a push
 * away from the rectangle, turns at a random speed and takes a random colour between the two colours of the configuration.
 * Then comes the routine that moves and draws the particle system declared next.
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

extern float floorf(float value);
extern float cosf(float value);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* Adds one more channel to a packed color. */
static __inline__ unsigned int AddChannel(unsigned int color, unsigned int channel)
{
    return color | channel;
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

typedef struct GENPAR_MobyFlameFireConfig {
    float lifetime;                         /* 0x00 */
    float pad_04;
    float size;                             /* 0x08 */
    char pad_0C[0x10];
    unsigned int colorLow;                  /* 0x1C */
    unsigned int colorHigh;                 /* 0x20 */
    float speed;                            /* 0x24 */
    char pad_28[4];
    float spin;                             /* 0x2C */
    char pad_30[4];
    float lifetimeStep;                     /* 0x34 */
    float sizeStep;                         /* 0x38 */
    char pad_3C[0x18];
    float speedStep;                        /* 0x54 */
    float spinStep;                         /* 0x58 */
} GENPAR_MobyFlameFireConfig;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                             /* 0x00 */
    VEC3 sideB;                             /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    VEC3 center;                            /* 0x24 */
} GENPAR_RectangleVolume;

typedef struct MobyFlameFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_MobyFlameFireConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA;                             /* 0x24 */
    float sinA;                             /* 0x28 */
    float cosStep;                          /* 0x2C */
    float sinStep;                          /* 0x30 */
    int color;                              /* 0x34 */
} MobyFlameFireParticle;

void GENPAR_MobyFlameFireEmit__FiPC26GENPAR_MobyFlameFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system,
    const GENPAR_MobyFlameFireConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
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
    float speed = config->speed;
    float speedStep = config->speedStep;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float ax = volume->sideA.x;
    float ay = volume->sideA.y;
    float az = volume->sideA.z;
    float bx = volume->sideB.x;
    float by = volume->sideB.y;
    float bz = volume->sideB.z;
    float nx = volume->normal.x;
    float ny = volume->normal.y;
    float nz = volume->normal.z;
    float now = time;
    int count;

    rand();
    while (wanted > 0) {
        MobyFlameFireParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        MobyFlameFireParticle *end;
        MobyFlameFireParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            VEC3 *v = &p->velocity;
            float r, decay, scale, age, vx, vy, vz, x, y, z, u, w, push;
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

            /* Anywhere in the rectangle, and pushed away from it. */
            r = rand();
            u = -1.0f + (2.0f * 4.6566128730773926e-10f) * r;
            x += ax * u;
            y += ay * u;
            z += az * u;
            r = rand();
            w = -1.0f + (2.0f * 4.6566128730773926e-10f) * r;
            x += bx * w;
            y += by * w;
            z += bz * w;
            r = rand();
            push = speed + speedStep * r;
            vx += nx * push;
            vy += ny * push;
            vz += nz * push;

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
typedef struct PuffConfig {
    char pad_00[0x18];
    float baseSize;                         /* 0x18 */
    char pad_1C[0x14];
    float sizeScale;                        /* 0x30 */
    float fadeScale;                        /* 0x34 */
    unsigned int color;                     /* 0x38 */
    float alpha;                            /* 0x3C */
} PuffConfig;

typedef struct PuffParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const PuffConfig *config;               /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float scale;                            /* 0x24 */
} PuffParticle;

static int func_L01_14BC98(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    unsigned int width;
    unsigned int height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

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
        PuffParticle *p = (PuffParticle *)node->data + node->first;
        PuffParticle *end = p + node->count;

        do {
            const PuffConfig *config = p->config;
            float life = p->life - p->decay;
            float size, fade;
            float posX, posY, posZ;
            float x, y, w, inv, px, py, sx, sy, extentX, extentY;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            posX = p->pos.x + p->velocity.x;
            posY = p->pos.y + p->velocity.y;
            posZ = p->pos.z + p->velocity.z;
            p->pos.x = posX;
            p->pos.y = posY;
            p->pos.z = posZ;
            size = config->baseSize + config->sizeScale * life;
            fade = MinFloat(1.0f, config->fadeScale * life);
            size *= p->scale;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = posX * m00 + posY * m10 + posZ * m20 + m30;
                y = posX * m01 + posY * m11 + posZ * m21 + m31;
                w = posX * m03 + posY * m13 + posZ * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                px = x * inv;
                py = y * inv;
                sx = scaleX * (size * inv);
                sy = scaleY * (size * inv);
                extentX = fabsf(px) - sx;
                extentY = fabsf(py) - sy;
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            {
                VEC3 pos;
                unsigned int color = config->color | ((int)(config->alpha * fade) << 24);

                SetVec3(&pos, posX, posY, posZ);
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    size, size, color, 0,
                    0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - ((PuffParticle *)node->data + node->first);
    }
    return 0;
}
