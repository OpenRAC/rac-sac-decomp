/* GENPAR_FireLineSmokeEmit__FiPC26GENPAR_FireLineSmokeConfigPC22GENPAR_RectangleVolumePC4VEC3iff -- 3504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the smoke of a line of fire over a rectangle. Each one follows the velocity of the caller, is pushed away along the normal and turns at a random speed one way or the other. The second routine updates and draws the particles of the system declared next in the module.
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
extern float atan2f(float y, float x);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float angle, int unused, float u0, float v0, float u1, float v1);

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

/* Packs four float channels into an ABGR colour. */
static __inline__ unsigned int PackColor(float r, float g, float b, float a)
{
    unsigned int color = (int)a << 24;
    color |= (int)b << 16;
    color |= (int)g << 8;
    color |= (int)r;
    return color;
}

typedef struct GENPAR_FireLineSmokeConfig {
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
    char pad_38[0xC];
    float speedScale;                       /* 0x44 */
    float pitchScale;                       /* 0x48 */
} GENPAR_FireLineSmokeConfig;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                             /* 0x00 */
    VEC3 sideB;                             /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    VEC3 center;                            /* 0x24 */
} GENPAR_RectangleVolume;

typedef struct FireLineSmokeParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_FireLineSmokeConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw;                           /* 0x24 */
    float sinYaw;                           /* 0x28 */
    float cosPitch;                         /* 0x2C */
    float sinPitch;                         /* 0x30 */
    unsigned int color;                     /* 0x34 */
} FireLineSmokeParticle;

void GENPAR_FireLineSmokeEmit__FiPC26GENPAR_FireLineSmokeConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system, const GENPAR_FireLineSmokeConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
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
        FireLineSmokeParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        FireLineSmokeParticle *end, *p;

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

typedef struct LineSmokeConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
} LineSmokeConfig;

typedef struct LineSmokeParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const LineSmokeConfig *config;          /* 0x10 */
    float decay;                            /* 0x14 */
    float cosA, sinA;                       /* 0x18 */
    float cosStep, sinStep;                 /* 0x20 */
    unsigned int color;                     /* 0x28 */
} LineSmokeParticle;

/* One entry of the card buffer handed to the draw callback. */
typedef struct CardSlot {
    char bytes[16];
} CardSlot;

/* Brings an angle back between -pi and pi. */
static __inline__ float WrapAngle(float angle)
{
    float half, turns;
    int whole;

    if (0.0f <= angle) half = 3.1415927f;
    else half = -3.1415927f;
    angle += half;
    turns = angle / 6.2831855f;
    whole = (int)turns;
    turns = (float)whole;
    angle = angle - turns * 6.2831855f;
    return angle - half;
}

/* The angle of a direction; a vertical one counts as zero. */
static __inline__ float AngleOf(float sine, float cosine)
{
    if (cosine != 0.0f) return WrapAngle(atan2f(sine, cosine));
    return 0.0f;
}

static int func_L03_177668(CardSlot *cards, int cardCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    CardSlot *cardEnd = cards + cardCount;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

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
    for (node = group->next; node != group; node = node->next) {
        LineSmokeParticle *p, *end;

        /* Drop the particles that do not fit in the rest of the buffer. */
        if (cardEnd - cards < node->count * 6) {
            node->count = (cardEnd - cards) / 6;
            if (node->count == 0) continue;
        }
        p = (LineSmokeParticle *)node->data + node->first;
        end = p + node->count;

        do {
            const LineSmokeConfig *config = p->config;
            float life = p->life - p->decay;
            float cosA, sinA, c, s, cs, ss, size;
            float posX, posY, posZ;
            float x, y, w, inv, sx, sy, cosX, sinX, sinY, cosY, extentX, extentY;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            posX = p->pos.x;
            posY = p->pos.y;
            posZ = p->pos.z;
            ss = p->sinStep;
            cs = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = cs * c - ss * s;
            sinA = cs * s + ss * c;
            size = (1.0f - life) * config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = posX * m00 + posY * m10 + posZ * m20 + m30;
                y = posX * m01 + posY * m11 + posZ * m21 + m31;
                w = posX * m03 + posY * m13 + posZ * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                sx = scaleX * (size * inv);
                sy = scaleY * (size * inv);
                cosX = cosA * sx;
                sinX = sinA * sx;
                sinY = sinA * sy;
                cosY = cosA * sy;
                extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            {
                VEC3 pos;
                unsigned int color;
                float red = (float)(p->color & 0xFF);
                float green = (float)((p->color >> 8) & 0xFF);
                float blue = (float)((p->color >> 16) & 0xFF);

                color = PackColor(red * life, green * life, blue * life, (float)((p->color >> 24) & 0xFF) * life);
                SetVec3(&pos, posX, posY, posZ);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    size, size, color, AngleOf(sinA, cosA), 0,
                    0.0f, 1.0f, 0.0f, 1.0f);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - ((LineSmokeParticle *)node->data + node->first);
    }
    return 0;
}
