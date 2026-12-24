/* GENPAR_SnowboardClumpEmit__FiPC27GENPAR_SnowboardClumpConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 2724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the clumps of snow thrown up by the snowboard inside a cone: each one follows the velocity of the caller, is pushed
 * away from the tip and shows a random, randomly turned cell of the texture. Then comes the routine that moves and draws
 * the spray, whose particles are dropped as soon as they leave the screen. As in the retail code, the first random number
 * is not used and a minimum of zero is added to the spread angle.
 *
 * Adapted from rac-sac-decomp src/levels/08_snowboard/GENPAR_SnowboardSprayEmit__FiPC27GENPAR_SnowboardSprayConfigPC17GENPAR_ConeVolumePC4VEC3iff.c.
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
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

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

/* Brings an angle that is at most one turn out of range back to -pi..pi. */
static __inline__ float NormalizeAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

typedef struct GENPAR_SnowboardClumpConfig {
    char pad_00[0x4];
    float minSize;                          /* 0x04 */
    char pad_08[0xC];
    float minSpeed;                         /* 0x14 */
    char pad_18[0x4];
    float gravity;                          /* 0x1C */
    unsigned int rows;                      /* 0x20 */
    unsigned int columns;                   /* 0x24 */
    float decay;                            /* 0x28 */
    float sizeScale;                        /* 0x2C */
    float speedScale;                       /* 0x30 */
} GENPAR_SnowboardClumpConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 apex;                              /* 0x24 */
    char pad_30[4];
    float minDistance;                      /* 0x34 */
    float maxDistance;                      /* 0x38 */
    float minTurn;                          /* 0x3C */
    float maxTurn;                          /* 0x40 */
    float distanceScale;                    /* 0x44 */
    float spreadScale;                      /* 0x48 */
    float turnScale;                        /* 0x4C */
} GENPAR_ConeVolume;

typedef struct SnowboardClumpParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_SnowboardClumpConfig *config; /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int uv0;                       /* 0x24 */
    unsigned int uv1;                       /* 0x28 */
    unsigned char turn;                     /* 0x2C */
} SnowboardClumpParticle;

void GENPAR_SnowboardClumpEmit__FiPC27GENPAR_SnowboardClumpConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const GENPAR_SnowboardClumpConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    unsigned int rows = config->rows;
    unsigned int cells = rows * config->columns;
    unsigned int columns = config->columns;
    float minDistance = volume->minDistance;
    float distanceScale = volume->distanceScale;
    float spreadScale = volume->spreadScale;
    float minTurn = volume->minTurn;
    float turnScale = volume->turnScale;
    int width, height;
    int count;
    unsigned int material = PAR_GetSystemMaterial__Fi(system);

    DRAW_GetTextureSize__FPiT0i(&width, &height, material >> 20);
    {
        unsigned int cellU = width / columns;
        unsigned int cellV = height / rows;
        float apexX = volume->apex.x;
        float apexY = volume->apex.y;
        float apexZ = volume->apex.z;
        float m00 = volume->axisX.x;
        float m01 = volume->axisX.y;
        float m02 = volume->axisX.z;
        float m10 = volume->axisY.x;
        float m11 = volume->axisY.y;
        float m12 = volume->axisY.z;
        float m20 = volume->axisZ.x;
        float m21 = volume->axisZ.y;
        float m22 = volume->axisZ.z;
        float start = time;

        rand();
        while (wanted > 0) {
            SnowboardClumpParticle *first = PAR_Emit__FPiii(&count, system, wanted);
            SnowboardClumpParticle *end, *p;

            if (count == 0) {
                break;
            }
            end = first + count;
            for (p = first; p != end; p++) {
                float random, age, size;
                float posX, posY, posZ, velX, velY, velZ, speed;
                float distance, turn, spread, cosTurn, sinTurn, cosSpread, sinSpread, alongX, alongY, dirX, dirY, dirZ;
                unsigned int cell, quarter, u0, v0, u1, v1;

                random = (float)rand();
                size = minSize + sizeScale * random;
                age = 1.0f - start;
                velX = velocity->x;
                velY = velocity->y;
                velZ = velocity->z;
                posX = apexX + velX * age;
                posY = apexY + velY * age;
                posZ = apexZ + velZ * age;
                velY += config->gravity * age;
                random = (float)rand();
                distance = minDistance + distanceScale * random;
                random = (float)rand();
                turn = NormalizeAngle(minTurn + turnScale * random);
                cosTurn = cosf(turn);
                sinTurn = SinFromCos(turn, cosTurn);
                random = (float)rand();
                spread = spreadScale * random + 0.0f;
                cosSpread = cosf(spread);
                sinSpread = SinFromCos(spread, cosSpread);
                alongX = cosTurn * sinSpread;
                alongY = sinTurn * sinSpread;
                dirX = cosSpread * m20 + alongY * m10 + alongX * m00;
                dirY = cosSpread * m21 + alongY * m11 + alongX * m01;
                dirZ = cosSpread * m22 + alongY * m12 + alongX * m02;
                posX += dirX * distance;
                posY += dirY * distance;
                posZ += dirZ * distance;
                random = (float)rand();
                speed = minSpeed + speedScale * random;
                velX += dirX * speed;
                velY += dirY * speed;
                velZ += dirZ * speed;
                p->size = size;
                SetVec3(&p->pos, posX, posY, posZ);
                SetVec3(&p->velocity, velX, velY, velZ);
                p->life = 1.0f - age * config->decay;
                p->config = config;

                /* A random cell of the texture, in one of its eight orientations. */
                random = (float)rand();
                cell = ((unsigned int)random >> 15) % cells;
                u0 = cell / rows * cellU;
                v0 = cell % rows * cellV;
                u1 = u0 + cellU;
                v1 = v0 + cellV;
                random = (float)rand();
                quarter = (unsigned int)random >> 28;
                if (quarter >= 4) {
                    p->turn = quarter - 4;
                    p->uv0 = u0 | (v1 << 16);
                    p->uv1 = u1 | (v0 << 16);
                } else {
                    p->turn = quarter;
                    p->uv0 = u0 | (v0 << 16);
                    p->uv1 = u1 | (v1 << 16);
                }
                start += timeStep;
            }
            wanted -= count;
        }
    }
}

/* The particles of the spray, which is declared next in the original file. */
typedef struct SprayConfig {
    char pad_00[0xC];
    float size;                             /* 0x0C */
    char pad_10[0x18];
    float decay;                            /* 0x28 */
    char pad_2C[4];
    unsigned int color;                     /* 0x30 */
    float alpha;                            /* 0x34 */
} SprayConfig;

typedef struct SprayParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const SprayConfig *config;              /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosA, sinA;                       /* 0x20 */
    float cosStep, sinStep;                 /* 0x28 */
} SprayParticle;

static int func_L08_0E5EA8(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
        SprayParticle *p = (SprayParticle *)node->data + node->first;
        SprayParticle *end = p + node->count;

        do {
            const SprayConfig *config = p->config;
            float life = p->life - config->decay;
            float cosA, sinA, c, s, cs, ss, size;
            float posX, posY, posZ;
            float x, y, w, inv, sx, sy, cosX, sinX, sinY, cosY, extentX, extentY;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            posX = p->pos.x + p->velocity.x;
            posY = p->pos.y + p->velocity.y;
            posZ = p->pos.z + p->velocity.z;
            p->pos.x = posX;
            p->pos.y = posY;
            p->pos.z = posZ;
            ss = p->sinStep;
            cs = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = cs * c - ss * s;
            sinA = cs * s + ss * c;
            size = config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            /* A card behind the camera or completely off screen is dropped. */
            do {
                x = posX * m00 + posY * m10 + posZ * m20 + m30;
                y = posX * m01 + posY * m11 + posZ * m21 + m31;
                w = posX * m03 + posY * m13 + posZ * m23 + m33;
                if (w < 0.1f) goto remove;
                inv = 1.0f / w;
                sx = scaleX * (size * inv);
                sy = scaleY * (size * inv);
                cosX = cosA * sx;
                sinX = sinA * sx;
                sinY = sinA * sy;
                cosY = cosA * sy;
                extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                if (limitX < extentX) goto remove;
                if (limitY < extentY) goto remove;
            } while (0);
            {
                VEC3 pos;
                unsigned int color = config->color | ((int)(config->alpha * life) << 24);

                SetVec3(&pos, posX, posY, posZ);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    size * 0.25f, size * 0.25f, color, cosA, sinA, 0,
                    0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
            }
            p++;
            continue;
        remove:
            *p = *--end;
        } while (p != end);
        node->count = end - ((SprayParticle *)node->data + node->first);
    }
    return 0;
}
