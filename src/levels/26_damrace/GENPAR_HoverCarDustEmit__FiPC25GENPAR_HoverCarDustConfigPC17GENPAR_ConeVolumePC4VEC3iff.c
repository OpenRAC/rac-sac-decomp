/* GENPAR_HoverCarDustEmit__FiPC25GENPAR_HoverCarDustConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 2668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the dust that the hover car raises, inside a cone. Each particle follows
 * the velocity of the caller, is pushed away from the tip and turns at a random
 * speed one way or the other. The second routine updates and draws the particles
 * of the system declared next in the module.
 * Adapted from rac-sac-decomp src/levels/15_highstakes/GENPAR_ClankRocketKickEmit__FiPC28GENPAR_ClankRocketKickConfigPC17GENPAR_ConeVolumePC4VEC3iff_L15.c.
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
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern float floorf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, int index, float u0, float u1, float v0, float v1);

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

typedef struct GENPAR_HoverCarDustConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSize;                          /* 0x08 */
    char pad_0C[0x10];
    float minSpeed;                         /* 0x1C */
    char pad_20[0x4];
    float minPitch;                         /* 0x24 */
    char pad_28[0x4];
    float lifeScale;                        /* 0x2C */
    float sizeScale;                        /* 0x30 */
    char pad_34[0xC];
    float speedScale;                       /* 0x40 */
    float pitchScale;                       /* 0x44 */
} GENPAR_HoverCarDustConfig;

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

typedef struct HoverCarDustParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_HoverCarDustConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw, sinYaw;                   /* 0x24 */
    float cosPitch, sinPitch;               /* 0x2C */
} HoverCarDustParticle;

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

void GENPAR_HoverCarDustEmit__FiPC25GENPAR_HoverCarDustConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const GENPAR_HoverCarDustConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float minDistance = volume->minDistance;
    float distanceScale = volume->distanceScale;
    float spreadScale = volume->spreadScale;
    float minTurn = volume->minTurn;
    float turnScale = volume->turnScale;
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
    int count;

    rand();
    while (wanted > 0) {
        HoverCarDustParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        HoverCarDustParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, life, decay, size, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float velX, velY, velZ, posX, posY, posZ;
            float distance, turn, spread, cosTurn, sinTurn, cosSpread, sinSpread, alongX, alongY, dirX, dirY, dirZ, speed;

            age = 1.0f - start;
            random = (float)rand();
            life = minLife + lifeScale * random;
            decay = 1.0f / life;
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = apexX + velX * age;
            posY = apexY + velY * age;
            posZ = apexZ + velZ * age;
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
            p->config = config;
            p->life = 1.0f - age * decay;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* Projects a card on the screen; jumps to the label when the card is behind the camera or off the screen. */
#define SKIP_HIDDEN_CARD(px, py, pz, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, sx, sy, screenX, screenY, nearX, nearY; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        screenX = x * inv; \
        screenY = y * inv; \
        sx = scaleX * (size * inv); \
        sy = scaleY * (size * inv); \
        nearX = fabsf(screenX) - sx; \
        nearY = fabsf(screenY) - sy; \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

typedef struct PuffConfig {
    char pad_00[0x14];
    float baseSize;                         /* 0x14 */
    char pad_18[0x14];
    float growth;                           /* 0x2C */
    unsigned int color;                     /* 0x30 */
    float alpha;                            /* 0x34 */
} PuffConfig;

typedef struct PuffParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const PuffConfig *config;               /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float scale;                            /* 0x24 */
} PuffParticle;

static int func_L26_0F3E58(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    unsigned int width, height;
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
            float posX, posY, posZ, size;
            unsigned int color;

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
            size = config->baseSize + config->growth * life;
            size *= p->scale;
            SKIP_HIDDEN_CARD(posX, posY, posZ, size, next);
            color = config->color | ((int)(config->alpha * life) << 24);
            DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &p->pos, PAR_GetSystemMaterial__Fi(group->system),
                size, size, color, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
        next:
            p++;
        } while (p != end);
        node->count = end - ((PuffParticle *)node->data + node->first);
    }
    return 0;
}
