/* GENPAR_ClankRocketBootEmit__FiPC28GENPAR_ClankRocketBootConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff -- 3032 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the exhaust particles of the rocket boots inside a cone: each one starts
 * at a random distance from the tip, flies away along its own direction and
 * remembers the matrix of the boot. The second routine moves the particles of the
 * system declared next and writes their rotated sprites. The original also calls rand() once before the
 * loop without using the result, and writes the first and last corners of each sprite
 * twice.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/GENPAR_QwarkRocketEmit__FiPC24GENPAR_QwarkRocketConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff_L05.c.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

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

typedef struct GENPAR_ClankRocketBootConfig {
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
} GENPAR_ClankRocketBootConfig;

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

typedef struct ClankRocketBootParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_ClankRocketBootConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw, sinYaw;                   /* 0x24 */
    float cosPitch, sinPitch;               /* 0x2C */
    const MATRIX4 *matrix;                  /* 0x34 */
} ClankRocketBootParticle;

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

void GENPAR_ClankRocketBootEmit__FiPC28GENPAR_ClankRocketBootConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(int system, const GENPAR_ClankRocketBootConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, const MATRIX4 *matrix, int wanted, float time, float timeStep)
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
        ClankRocketBootParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        ClankRocketBootParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, lifetime, decay, spin, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float velX, velY, velZ, posX, posY, posZ;
            float distance, turn, spread, cosTurn, sinTurn, cosSpread, sinSpread, alongX, alongY, dirX, dirY, dirZ, speed;

            age = 1.0f - start;
            random = (float)rand();
            lifetime = minLife + lifeScale * random;
            decay = 1.0f / lifetime;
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
            p->matrix = matrix;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* Packs three float channels into one colour. */
static __inline__ unsigned int PackRGB(float red, float green, float blue)
{
    return ((int)blue << 16) | ((int)green << 8) | (int)red;
}

typedef struct KickFireConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
    char pad_14[0x14];
    float drag;                             /* 0x28 */
    char pad_2C[0x8];
    unsigned int opacity;                   /* 0x34 */
    float red, green, blue;                 /* 0x38 */
} KickFireConfig;

typedef struct KickFireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const KickFireConfig *config;           /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
} KickFireParticle;

static int func_L01_146C98(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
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
        KickFireParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 6) {
            node->count = (vertexEnd - v) / 6;
            if (node->count == 0)
                continue;
        }
        p = (KickFireParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const KickFireConfig *config = p->config;
            float life = p->life - p->decay;
            float vx, vy, vz, px, py, pz, half, c, s, ds, dc, cosA, sinA;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vx = p->velocity.x * config->drag;
            vy = p->velocity.y * config->drag;
            vz = p->velocity.z * config->drag;
            px = p->pos.x + vx;
            py = p->pos.y + vy;
            pz = p->pos.z + vz;
            p->velocity.x = vx;
            p->velocity.z = vz;
            p->velocity.y = vy;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = life * config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            PROJECT_CARD(px, py, pz, cosA, sinA, half, next);
            color = PackRGB(config->red * life, config->green * life, config->blue * life) | config->opacity;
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
        node->count = end - ((KickFireParticle *)node->data + node->first);
    }
    return v - vertices;
}
