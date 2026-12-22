/* GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff -- 3128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the fire of the plasma whip over a rectangle. Each one follows the velocity of the caller, is pushed away along the normal and turns at a random speed one way or the other. The second routine updates and draws the particles of the system declared next in the module.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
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
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern float cosf(float x);
extern float floorf(float x);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* Packs four float channels into an ABGR colour. */
static __inline__ unsigned int PackColor(float r, float g, float b, float a)
{
    unsigned int color = (int)a << 24;
    color |= (int)b << 16;
    color |= (int)g << 8;
    color |= (int)r;
    return color;
}

typedef struct GENPAR_PlasmaWhipFireConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSize;                          /* 0x08 */
    char pad_0C[0xC];
    unsigned int minColor;                  /* 0x18 */
    unsigned int maxColor;                  /* 0x1C */
    float minSpeed;                         /* 0x20 */
    char pad_24[0x4];
    float minPitch;                         /* 0x28 */
    char pad_2C[0x4];
    float lifeScale;                        /* 0x30 */
    float sizeScale;                        /* 0x34 */
    char pad_38[0x14];
    float speedScale;                       /* 0x4C */
    float pitchScale;                       /* 0x50 */
} GENPAR_PlasmaWhipFireConfig;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                             /* 0x00 */
    VEC3 sideB;                             /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    VEC3 center;                            /* 0x24 */
} GENPAR_RectangleVolume;

typedef struct PlasmaWhipFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_PlasmaWhipFireConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw;                           /* 0x24 */
    float sinYaw;                           /* 0x28 */
    float cosPitch;                         /* 0x2C */
    float sinPitch;                         /* 0x30 */
    unsigned int color;                     /* 0x34 */
} PlasmaWhipFireParticle;

void GENPAR_PlasmaWhipFireEmit__FiPC27GENPAR_PlasmaWhipFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system, const GENPAR_PlasmaWhipFireConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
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
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float sideAX = volume->sideA.x;
    float sideAY = volume->sideA.y;
    float sideAZ = volume->sideA.z;
    float sideBX = volume->sideB.x;
    float sideBY = volume->sideB.y;
    float sideBZ = volume->sideB.z;
    float normalX = volume->normal.x;
    float normalY = volume->normal.y;
    float normalZ = volume->normal.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        PlasmaWhipFireParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        PlasmaWhipFireParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, size, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float posX, posY, posZ, velX, velY, velZ, speed;
            float sideU, sideV;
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
            sideU = random * 9.313226e-10f + -1.0f;
            posX += sideAX * sideU;
            posY += sideAY * sideU;
            posZ += sideAZ * sideU;
            random = (float)rand();
            sideV = random * 9.313226e-10f + -1.0f;
            posX += sideBX * sideV;
            posY += sideBY * sideV;
            posZ += sideBZ * sideV;
            random = (float)rand();
            speed = minSpeed + speedScale * random;
            velX += normalX * speed;
            velY += normalY * speed;
            velZ += normalZ * speed;
            random = (float)rand();
            yaw = random * 2.9258362e-09f + -3.1415927f;
            random = (float)rand();
            pitch = minPitch + pitchScale * random;
            random = (float)rand();
            pitch *= 1.0f - 2.0f * floorf(random * 4.656613e-10f + 0.5f);
            cosYaw = cosf(yaw);
            sinYaw = SinFromCos(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SinFromCos(pitch, cosPitch);
            p->cosYaw = cosYaw * size;
            p->sinYaw = sinYaw * size;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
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

static int func_L03_17A0C8(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
