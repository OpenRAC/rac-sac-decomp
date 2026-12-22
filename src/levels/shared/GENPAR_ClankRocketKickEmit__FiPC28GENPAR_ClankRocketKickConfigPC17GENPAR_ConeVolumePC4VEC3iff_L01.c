/* GENPAR_ClankRocketKickEmit__FiPC28GENPAR_ClankRocketKickConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 2868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the exhaust particles of the rocket kick inside a cone: each one starts at
 * a random distance from the tip and flies away along its own direction. The
 * second routine updates and draws the particles of the system declared next in
 * the module.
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

typedef struct GENPAR_ClankRocketKickConfig {
    float minLife;                          /* 0x00 */
    char pad_04[0x4];
    float minSpin;                          /* 0x08 */
    char pad_0C[0xC];
    float minSpeed;                         /* 0x18 */
    char pad_1C[0x4];
    float minPitch;                         /* 0x20 */
    char pad_24[0x8];
    float lifeScale;                        /* 0x2C */
    float spinScale;                        /* 0x30 */
    char pad_34[0x10];
    float speedScale;                       /* 0x44 */
    float pitchScale;                       /* 0x48 */
} GENPAR_ClankRocketKickConfig;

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

typedef struct ClankRocketKickParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_ClankRocketKickConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw, sinYaw;                   /* 0x24 */
    float cosPitch, sinPitch;               /* 0x2C */
} ClankRocketKickParticle;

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

void GENPAR_ClankRocketKickEmit__FiPC28GENPAR_ClankRocketKickConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const GENPAR_ClankRocketKickConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSpin = config->minSpin;
    float spinScale = config->spinScale;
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
        ClankRocketKickParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        ClankRocketKickParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, spin, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float velX, velY, velZ, posX, posY, posZ;
            float distance, turn, spread, cosTurn, sinTurn, cosSpread, sinSpread, alongX, alongY, dirX, dirY, dirZ, speed;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            spin = minSpin + spinScale * random;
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
            p->cosYaw = cosYaw * spin;
            p->sinYaw = sinYaw * spin;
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

typedef struct JetSmokeConfig {
    char pad_00[0x14];
    float baseSize;                         /* 0x14 */
    char pad_18[0x14];
    float lift;                             /* 0x2C */
    float drag;                             /* 0x30 */
    char pad_34[8];
    float sizeScale;                        /* 0x3C */
    unsigned int color;                     /* 0x40 */
    float alpha;                            /* 0x44 */
} JetSmokeConfig;

typedef struct JetSmokeParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const JetSmokeConfig *config;           /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
} JetSmokeParticle;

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

static int func_L01_1479D8(CardSlot *cards, int cardCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
        JetSmokeParticle *p, *end;

        /* Drop the particles that do not fit in the rest of the buffer. */
        if (cardEnd - cards < node->count * 6) {
            node->count = (cardEnd - cards) / 6;
            if (node->count == 0) continue;
        }
        p = (JetSmokeParticle *)node->data + node->first;
        end = p + node->count;

        do {
            const JetSmokeConfig *config = p->config;
            float life = p->life - p->decay;
            float cosA, sinA, c, s, cs, ss, size;
            float velX, velY, velZ;
            float posX, posY, posZ;
            float x, y, w, inv, sx, sy, cosX, sinX, sinY, cosY, extentX, extentY;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            velX = p->velocity.x * config->drag;
            velY = p->velocity.y * config->drag;
            velZ = p->velocity.z * config->drag;
            velY += config->lift;
            posX = p->pos.x + velX;
            posY = p->pos.y + velY;
            posZ = p->pos.z + velZ;
            p->velocity.x = velX;
            p->velocity.z = velZ;
            p->velocity.y = velY;
            p->pos.x = posX;
            p->pos.y = posY;
            p->pos.z = posZ;
            ss = p->sinStep;
            cs = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = cs * c - ss * s;
            sinA = cs * s + ss * c;
            size = config->baseSize + config->sizeScale * life;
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
                unsigned int color = config->color | ((int)(config->alpha * life) << 24);
                float angle;

                angle = WrapAngle(atan2f(sinA, cosA));
                SetVec3(&pos, posX, posY, posZ);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    size, size, color, angle, 0,
                    0.0f, 1.0f, 0.0f, 1.0f);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - ((JetSmokeParticle *)node->data + node->first);
    }
    return 0;
}
